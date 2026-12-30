#include "Library/Nerve/KinopioHouseSceneNrvPause.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterHolderForceShow.hpp"
#include "Layout/PauseMenu.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvGoBackCourseSelect.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvGoBackTitle.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/KinopioHouseSceneParts.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void KinopioHouseSceneNrvPause::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        pauseBgm(0xA);
        PauseMenu* pauseMenu = host->mPauseMenu;
        pauseMenu->appear();
        rp::forceShowCounterCoin();
        rp::invalidateGuideView3D();
    }
    al::holdSePause(5, 5);
    host->mCameraDirector->updateProjection();
    host->mLayoutKit->update();
    al::updateKitList(host->mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
    if (host->mPauseMenu->isEnd()) {
        rp::resumeAllBgm(0xA);
        rp::endForceShowCounterCoin();
        rp::validateGuideView3D();
        al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvWait);
        return;
    }
    if (host->mPauseMenu->isEndCourseSelect()) {
        rp::endForceShowCounterCoin();
        al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvGoBackCourseSelect);
        return;
    }
    if (!host->mPauseMenu->isEndTitle()) return;
    rp::stopBgm(0);
    rp::endForceShowCounterCoin();
    al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvGoBackTitle);
}
