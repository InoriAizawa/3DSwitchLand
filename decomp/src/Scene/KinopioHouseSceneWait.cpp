#include "Scene/KinopioHouseSceneWait.hpp"

#include "Camera/BottomScreenCamera.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvExit.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvPause.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvPhotoAlbum.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvPlayerDemo.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvPuppet.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvStopPlay.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "MapObj/PhotoAlbum.hpp"
#include "Player/PlayerHolder.hpp"
#include "Scene/IUseGoal.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void KinopioHouseScene::exeWait()
{
    mCameraDirector->update();
    BottomScreenCamera* bottomScreenCamera = mBottomScreenCamera;
    bottomScreenCamera->update();
    al::finishCameraUpdate();
    al::getSceneAudio()->update_001D58E0();
    mLiveActorKit->execute();
    KinopioHousePresentMessage* presentMessage = mPresentMessage;
    if (presentMessage) presentMessage->updateNerve();
    mLayoutKit->update();
    rp::getCommonLayoutHolder()->updateAreas();
    rp::getCounterHolder()->update();
    mItemStockDirector->update();
    if (rp::isPadTriggerStartOrSelect(0)) {
        al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvPause);
        return;
    }
    if (!al::isInAreaObj("KinopioHouseExitArea", rp::getPlayerPos())) {
        if (mIsRequestedPlayStop) {
            s32 v26 = mPlayStopDelay - 1;
            mPlayStopDelay = v26;
            if (v26 <= 0) {
                al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvStopPlay);
                return;
            }
        }
        if (rp::isPlayerBlinkFigure()) {
            al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvPlayerDemo);
            return;
        }
        if (mPlayerHolder->mIsPuppetActive) {
            al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvPuppet);
            return;
        }
        PhotoAlbum* photoAlbum = mPhotoAlbum;
        if (photoAlbum && photoAlbum->isOpenEnd()) {
            al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvPhotoAlbum);
            return;
        }
        IUseGoal* goalDoor = mGoalDoor;
        if (!goalDoor || !goalDoor->isDemoEnd()) return;
    }
    al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvExit);
}
