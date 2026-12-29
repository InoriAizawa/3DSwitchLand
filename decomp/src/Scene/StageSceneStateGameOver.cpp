#include "Scene/StageSceneStateGameOverParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/GameOverMenu.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/RotateVectorX.hpp"
#include "Library/Nerve/GameOverMenuNrvDecideContinue.hpp"
#include "Library/Nerve/GameOverMenuNrvDecideTitle.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvContinue.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvDemo.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvEnd.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvMenu.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvStandBy.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Player/PlayerHolder.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/StageSceneStateGameOver.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void rp::startGameOverBgm()
{
    const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("\203\121\201\133\203\200\203\111\201\133\203\157\201\133" /* ゲームオーバー */))->cstr();
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->startBgm(p);
}

void StageSceneStateGameOver::kill()
{
    mIsDead = true;
}

void StageSceneStateGameOver::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sStageSceneStateGameOverNrvStandBy);
    al::setSpecialLight("\203\121\201\133\203\200\203\111\201\133\203\157\201\133" /* ゲームオーバー */);
    al::invalidateFog();
    mIsStarted = false;
    rp::setStageSeType(0);
}

StageSceneStateGameOver::StageSceneStateGameOver(s32 a1, s32 a2)
{
    mHeader = NULL;
    mBottomPicture = NULL;
    mMenu = NULL;
    mDemoObjHolder = NULL;
    unkC = a1;
    unk10 = a2;
    mIsStarted = false;
}

void al::setSpecialLight(const char* name)
{
    if (al::getLightDirector()) al::getLightDirector()->mSpecialLightName = name;
}

bool rp::tryStartGameOverDemo(DemoSceneObjHolder* demoObjHolder)
{
    s32 v2 = (s32)((PlayerHolder*)al::getSceneObj(cSceneObjId_PlayerHolder))->tryStartPuppet();
    if (v2 != 0) {
        ((PlayerPuppet*)v2)->startAction("Wait");
        ((PlayerPuppet*)v2)->hide();
        demoObjHolder->appear();
        v2 = 1;
    }
    return v2;
}

bool GameOverMenu::isDecideTitle()
{
    s32 v2;
    if (mIsEnd && al::isNerve((al::LiveActor*)this, &sGameOverMenuNrvDecideTitle)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool GameOverMenu::isDecideContinue()
{
    s32 v2;
    if (mIsEnd && al::isNerve((al::LiveActor*)this, &sGameOverMenuNrvDecideContinue)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void StageSceneStateGameOverNrvDemo::execute(al::NerveKeeper* a1)
{
    StageSceneStateGameOver* host = (StageSceneStateGameOver*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mIsStarted = true;
        al::SimpleLayoutAppearWaitEnd* header = host->mHeader;
        header->appear();
        al::SimpleLayoutAppearWaitEnd* bottomPicture = host->mBottomPicture;
        bottomPicture->appear();
        host->mDemoObjHolder->startCut(0);
        rp::startGameOverBgm();
    }
    if (!host->mDemoObjHolder->isPlayerCutEnd()) return;
    al::setNerve((al::LiveActor*)host, &sStageSceneStateGameOverNrvMenu);
}

void StageSceneStateGameOverNrvContinue::execute(al::NerveKeeper* a1)
{
    StageSceneStateGameOver* host = (StageSceneStateGameOver*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mHeader->end();
        host->mDemoObjHolder->startCut(2);
    }
    if (!host->mDemoObjHolder->isPlayerCutEnd() || !al::isGreaterStep((al::IUseNerve*)host, 0x1E)) return;
    host->kill();
}

void StageSceneStateGameOverNrvMenu::execute(al::NerveKeeper* a1)
{
    StageSceneStateGameOver* host = (StageSceneStateGameOver*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mDemoObjHolder->startCut(1);
        GameOverMenu* menu = host->mMenu;
        menu->appear();
    }
    if (host->mMenu->isDecideContinue()) {
        al::setNerve((al::LiveActor*)host, &sStageSceneStateGameOverNrvContinue);
        return;
    }
    if (!host->mMenu->isDecideTitle()) return;
    rp::resumeAllBgm(0xA);
    al::setNerve((al::LiveActor*)host, &sStageSceneStateGameOverNrvEnd);
    host->kill();
}

void StageSceneStateGameOverNrvWait::execute(al::NerveKeeper* a1)
{
    StageSceneStateGameOver* host = (StageSceneStateGameOver*)a1->mHost;
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x14)) return;
    al::setNerve((al::LiveActor*)host, &sStageSceneStateGameOverNrvDemo);
}

void StageSceneStateGameOverNrvEnd::execute(al::NerveKeeper* a1)
{

}

void StageSceneStateGameOverNrvStandBy::execute(al::NerveKeeper* a1)
{
    StageSceneStateGameOver* host = (StageSceneStateGameOver*)a1->mHost;
    if (!rp::tryStartGameOverDemo(host->mDemoObjHolder)) return;
    al::setNerve((al::LiveActor*)host, &sStageSceneStateGameOverNrvWait);
}
