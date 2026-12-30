#include "Library/Nerve/StageSceneNrvPause.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterHolderForceShow.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Layout/PauseMenu.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCountEnd.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvDemo.hpp"
#include "Library/Nerve/StageSceneNrvGoBackCourseSelect.hpp"
#include "Library/Nerve/StageSceneNrvGoBackTitle.hpp"
#include "Library/Nerve/StageSceneNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/StageScene.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void StageSceneNrvPause::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        pauseBgm(0xA);
        PauseMenu* pauseMenu = host->mPauseMenu;
        pauseMenu->appear();
        rp::forceShowCounterCoin();
        rp::invalidateGuideView3D();
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->startPause();
    }
    host->mCameraDirector->updateProjection();
    host->mLayoutKit->update();
    al::updateKitList(host->mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
    al::holdSePause(5, 5);
    if (!host->mPauseMenu->isEnd()) {
        if (host->mPauseMenu->isEndCourseSelect()) {
            rp::stopBgm(0);
            rp::endForceShowCounterCoin();
            al::setNerve((al::LiveActor*)host, &sStageSceneNrvGoBackCourseSelect);
            host->kill();
            return;
        }
        if (host->mPauseMenu->isEndTitle()) {
            rp::stopBgm(0);
            rp::endForceShowCounterCoin();
            al::setNerve((al::LiveActor*)host, &sStageSceneNrvGoBackTitle);
            host->kill();
        }
    } else {
        rp::resumeAllBgm(0xA);
        rp::endForceShowCounterCoin();
        rp::validateGuideView3D();
        al::setNerve((al::LiveActor*)host, &sStageSceneNrvPlay);
        CounterTimeLimit* counterTimeLimit2 = host->mCounterTimeLimit;
        if (counterTimeLimit2) counterTimeLimit2->endPause();
    }
}

// Remembers whether the clock stood already, so that the end of the pause does not start it.
void CounterTimeLimit::startPause()
{
    if (al::isNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop)) {
        mIsStoppedBeforePause = true;
    } else if (!al::isNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop)) {
        al::setNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop);
    }
}

void CounterTimeLimit::endPause()
{
    if (!mIsStoppedBeforePause && al::isNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop)) {
        if (mTimeUpWaitStep == 0x14) {
            al::setNerve((al::LiveActor*)this, &sCounterTimeLimitNrvCount);
        } else {
            al::setNerve((al::LiveActor*)this, &sCounterTimeLimitNrvCountEnd);
        }
    }
    mIsStoppedBeforePause = false;
}
