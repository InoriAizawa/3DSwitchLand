#include "Library/Nerve/ProductStateStageNrvPlay.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/StartEvent.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeCurtainNrvOpen.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void WipeCurtain::startOpen()
{
    al::setNerve((al::LiveActor*)this, &sWipeCurtainNrvOpen);
}

s32 StageScene::getWipeOpenStep()
{
    StartEvent* startEvent = mStartEvent;
    if (!startEvent) return (s32)startEvent;
    return startEvent->getWipeOpenStep();
}

void ProductStateStageNrvPlay::execute(al::NerveKeeper* a1)
{
    ProductStateStage* host = (ProductStateStage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        StageScene* stageScene = host->mStageScene;
        stageScene->appear();
        host->mProductSequence->mCurrentScene = host->mStageScene;
        al::startSeVolume("\203\130\203\145\201\133\203\127\212\112\216\156\203\112\201\133\203\145\203\223" /* ステージ開始カーテン */, 0);
    }
    if (al::isStep((al::IUseNerve*)host, host->mStageScene->getWipeOpenStep())) {
        host->mWipeCurtain->startOpen();
        host->mWipeCurtainLower->startOpen(-1);
    }
    if (al::isStep((al::IUseNerve*)host, host->mStageScene->getWipeOpenStep() + 7)) al::startSeVolume("\222\312\217\355" /* 通常 */, 5);
    StageScene* stageScene2 = host->mStageScene;
    stageScene2->movement();
    rp::requestCaptureByScene(host->mProductSequence, host->mStageScene);
    if (host->mStageScene->mIsAlive) return;
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateStageNrvDestroy);
}
