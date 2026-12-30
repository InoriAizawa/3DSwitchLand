#include "Scene/StageScenePlay.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/StageSceneNrvClear.hpp"
#include "Library/Nerve/StageSceneNrvDemo.hpp"
#include "Library/Nerve/StageSceneNrvGoal.hpp"
#include "Library/Nerve/StageSceneNrvItemStock.hpp"
#include "Library/Nerve/StageSceneNrvKoopaLastDoor.hpp"
#include "Library/Nerve/StageSceneNrvMiss.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Nerve/StageSceneNrvPlayerDemo.hpp"
#include "Library/Nerve/StageSceneNrvStop.hpp"
#include "Library/Nerve/StageSceneNrvTimeUp.hpp"
#include "Library/Nerve/StageSceneNrvWorldWarp.hpp"
#include "MapObj/DokanWorldWarp.hpp"
#include "MapObj/KoopaDoorLast.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerPowerUpCheck.hpp"
#include "Scene/IUseGoal.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/StageScene.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void StageScene::exePlay()
{
    updatePlay();
    mPlayFrameNum++;
    if (mPauseInvalidTimer <= 0 && rp::isPadTriggerStartOrSelect(0) && !mItemStockDirector->isStopStage()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvPause);
        return;
    }
    IUseGoal* poleGoal = mPoleGoal;
    if (poleGoal && poleGoal->isCaught()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvGoal);
        return;
    }
    DokanWorldWarp* dokanWorldWarp = mDokanWorldWarp;
    if (dokanWorldWarp && dokanWorldWarp->isCaught()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvWorldWarp);
        return;
    }
    MysteryBoxRuleObj* mysteryBoxRuleObj = mMysteryBoxRuleObj;
    if (mysteryBoxRuleObj && mysteryBoxRuleObj->isCaught()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvClear);
        kill();
        return;
    }
    KoopaDoorLast* koopaDoorLast = mKoopaDoorLast;
    if (koopaDoorLast && koopaDoorLast->isEntered()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvKoopaLastDoor);
        return;
    }
    if (rp::isPlayerDead() || rp::isPlayerBind()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvMiss);
        return;
    }
    CounterTimeLimit* counterTimeLimit = mCounterTimeLimit;
    if (counterTimeLimit && counterTimeLimit->isTimeUp()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvTimeUp);
        return;
    }
    if (mIsRequestedPlayStop) {
        s32 playStopDelay = mPlayStopDelay;
        mPlayStopDelay = playStopDelay - 1;
        if (playStopDelay <= 0) {
            al::setNerve((al::LiveActor*)this, &sStageSceneNrvStop);
            return;
        }
    }
    if (rp::isPlayerBlinkFigure()) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvPlayerDemo);
        return;
    }
    if (mPlayerHolder->mIsPuppetActive) {
        al::setNerve((al::LiveActor*)this, &sStageSceneNrvDemo);
        return;
    }
    if (!mItemStockDirector->isStopStage()) return;
    al::setNerve((al::LiveActor*)this, &sStageSceneNrvItemStock);
}
