#include "Library/Nerve/StageSceneNrvDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/BottomScreenCamera.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/CounterHolderEndHide.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/StageScene.hpp"
#include "System/Application.hpp"

void StageSceneNrvDemo::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::hideCounterCoin();
        al::SimpleLayoutAppearWaitEnd* cinemaFrame = host->mCinemaFrame;
        cinemaFrame->appear();
        rp::invalidateStageOperation();
        host->mSoundListenerChanger->start("\203\146\203\202" /* デモ */);
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->stop();
    }
    host->mCameraDirector->update();
    BottomScreenCamera* bottomScreenCamera = host->mBottomScreenCamera;
    bottomScreenCamera->update();
    al::getSceneAudio()->update_001D58E0();
    host->mLiveActorKit->execute();
    host->mLayoutKit->update();
    rp::getCommonLayoutHolder()->updateAreas();
    rp::getCounterHolder()->update();
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->update();
    if (host->mPlayerHolder->mIsPuppetActive) return;
    rp::endHideCounterCoin();
    host->mSoundListenerChanger->end();
    rp::validateSceneInput();
    host->mCinemaFrame->end();
    CounterTimeLimit* counterTimeLimit2 = host->mCounterTimeLimit;
    if (counterTimeLimit2) counterTimeLimit2->restart();
    al::setNerve((al::LiveActor*)host, &sStageSceneNrvPlay);
}
