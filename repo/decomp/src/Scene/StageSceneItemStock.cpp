#include "Scene/StageSceneItemStock.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/BottomScreenCamera.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/CounterHolderEndHide.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvDemo.hpp"
#include "Library/Nerve/StageSceneNrvPlay.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/StageScene.hpp"

void StageScene::exeItemStock()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        rp::hideCounterCoin();
        rp::invalidateStageOperation();
        CounterTimeLimit* counterTimeLimit = mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->stop();
        rp::changeBgmVolume(2, 0xA);
    }
    if (!mPatapataWingWarper->isWarping()) {
        mLayoutKit->update();
        al::updateKitList(mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
        mItemStockDirector->update();
        al::holdSePause(5, 5);
    } else {
        mCameraDirector->update();
        BottomScreenCamera* bottomScreenCamera = mBottomScreenCamera;
        bottomScreenCamera->update();
        al::getSceneAudio()->update_001D58E0();
        mLiveActorKit->execute();
        mLayoutKit->update();
        rp::getCommonLayoutHolder()->updateAreas();
        rp::getCounterHolder()->update();
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->update();
        mPatapataWingWarper->update();
    }
    if (mItemStockDirector->isStopStage() || mPatapataWingWarper->isWarping()) return;
    rp::endHideCounterCoin();
    rp::validateSceneInput();
    CounterTimeLimit* counterTimeLimit2 = mCounterTimeLimit;
    if (counterTimeLimit2) counterTimeLimit2->restart();
    if (mPlayerHolder->mIsPuppetActive) mPlayerHolder->endPuppet();
    rp::changeBgmVolume(0, 0xA);
    al::setNerve((al::LiveActor*)this, &sStageSceneNrvPlay);
}
