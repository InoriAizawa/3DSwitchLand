#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/TitleMenu.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/Camera/CameraReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndOpen.hpp"
#include "Library/Nerve/TitleSceneNrvTitleMenu.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/TitleScene.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

// The recorded play behind the title is over: behind a white wipe the player is put at the first start position, and once it opens at the second one, where it can be moved freely.
void TitleScene::exeDemoEnd()
{
    al::BgmTrackState bgmTrackState;
    if (!mIsDemoEnd) al::holdSeVolume("\203\136\203\103\203\147\203\213\203\146\203\202" /* タイトルデモ */, 0, 0, 1);
    if (!al::isNerve((al::LiveActor*)this, &sTitleSceneNrvDemoEndClose)) {
        al::requestCameraReset();
        al::resetCurrentCamera();
        if (al::isGreaterEqualStep((al::IUseNerve*)this, 0x14) && rp::tryStartPuppet(&mPlayerPuppet)) {
            rp::setPuppetTrans(mPlayerPuppet, mStartTrans[1]);
            rp::setPuppetRotate(mPlayerPuppet, mStartRotate[1]);
            rp::endPuppet(&mPlayerPuppet);
            mWipe->startOpen(-1);
            mIsDemoEnd = true;
            al::setNerve((al::LiveActor*)this, &sTitleSceneNrvTitleMenu);
        }
    } else {
        if (al::isFirstStep((al::IUseNerve*)this)) {
            mTitleMenu->setActive(false);
            mWipe->startClose(-1);
            stopTitleBgm(0xF);
        }
        if (mWipe->isCloseEnd() && rp::tryStartPuppet(&mPlayerPuppet)) {
            rp::startPuppetAction(mPlayerPuppet, "Wait");
            rp::setPuppetTrans(mPlayerPuppet, mStartTrans[0]);
            rp::setPuppetRotate(mPlayerPuppet, mStartRotate[0]);
            rp::endPuppet(&mPlayerPuppet);
            rp::changePlayerFigure(0);
            TitleLogo* titleLogo = mTitleLogo;
            titleLogo->kill();
            al::setNerve((al::LiveActor*)this, &sTitleSceneNrvDemoEndOpen);
            al::startStageBgm("Stage");
            bgmTrackState.mTracks[0] = -1;
            bgmTrackState.mTracks[1] = -1;
            bgmTrackState.mTracks[3] = -1;
            bgmTrackState.mTracks[2] = 1;
            al::changeStageBgmTracks(bgmTrackState, 0);
        }
    }
}

void al::startStageBgm(const char* name)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->startStageBgm(name);
}

void al::BgmDirector::startStageBgm(const char* name)
{
    mLineDirector->startStageLineAuto(name);
    al::setNerve((al::LiveActor*)this, &sBgmDirectorNrvPlay);
}

void al::changeStageBgmTracks(const al::BgmTrackState& state, s32 step)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->changeStageBgmTracks(state, step);
}

void al::BgmLineDirector::changeStageBgmTracks(const al::BgmTrackState& state, s32 step)
{
    mStageLine->changeTracks(state, step);
}

void TitleSceneNrvDemoEndClose::execute(al::NerveKeeper* a1)
{
    ((TitleScene*)a1->mHost)->exeDemoEnd();
}
