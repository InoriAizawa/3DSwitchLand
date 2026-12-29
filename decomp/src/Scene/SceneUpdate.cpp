#include "Scene/SceneUpdate.hpp"

#include "Camera/BottomScreenCamera.hpp"
#include "Camera/CameraShaker.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Layout/CounterHolder.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraDashAngleTuner.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraFunction.hpp"
#include "Library/Camera/CameraRotator.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/StageScene.hpp"
#include "Sound/SeVolumeDirector.hpp"
#include "Types.hpp"

// The world stands still, only the player goes on: for misses and for changes of the player's figure.
void StageScene::updatePlayer(bool isUpdateEffect)
{
    al::updateKitList(mLiveActorKit, "\203\116\203\212\203\142\203\163\203\223\203\117" /* クリッピング */);
    al::updateKitList(mLiveActorKit, "\213\363" /* 空 */);
    al::updateKitList(mLiveActorKit, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    al::updateKitList(mLiveActorKit, "\203\146\203\202" /* デモ */);
    al::updateKitList(mLiveActorKit, "\203\146\203\202[\211\145\202\310\202\265]" /* デモ[影なし] */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133[Movement]" /* プレイヤー[Movement] */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374\202\121" /* プレイヤー装飾２ */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200" /* プレイヤー影ボリューム */);
    al::updateKitList(mLiveActorKit, "\203\164\203\110\203\117\203\146\203\102\203\214\203\116\203\136\201\133" /* フォグディレクター */);
    if (isUpdateEffect) {
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147" /* エフェクト */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\203\170\201\133\203\130\202\121\202\143\201\152" /* エフェクト（ベース２Ｄ） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\202\121\202\143\201\152" /* エフェクト（２Ｄ） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\211\272\211\346\226\312\203\170\201\133\203\130\202\121\202\143\201\152" /* エフェクト（下画面ベース２Ｄ） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\211\272\211\346\226\312\202\121\202\143\201\152" /* エフェクト（下画面２Ｄ） */);
    }
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\203\166\203\214\203\103\203\204\201\133\201\152" /* エフェクト（プレイヤー） */);
    mLayoutKit->update();
    rp::getCommonLayoutHolder()->updateAreas();
    rp::getCounterHolder()->update();
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->update();
    al::updateKitList(mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
}

void al::holdSeVolumeSystem(const char* presetName, s32 startFrames, s32 endFrames)
{
    al::SeDirector* seDirector = al::getSeDirector();
    ((SeVolumeModifierHolder*)field<s32>(seDirector, 0x10))->hold(0, presetName, startFrames, endFrames, 1);
}

void StageScene::updatePlay()
{
    mCameraDirector->update();
    BottomScreenCamera* bottomScreenCamera = mBottomScreenCamera;
    bottomScreenCamera->update();
    al::getSceneAudio()->update_001D58E0();
    al::finishCameraUpdate();
    mLiveActorKit->execute();
    mLayoutKit->update();
    rp::getCommonLayoutHolder()->updateAreas();
    rp::getCounterHolder()->update();
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->update();
    mItemStockDirector->update();
}

void ItemStockDirector::update()
{
    updateNerve();
}

void ItemDirector::update()
{
    mCoinCharger->updateNerve();
}

CameraShaker* rp::getCameraShaker()
{
    return (CameraShaker*)al::getSceneObj(cSceneObjId_CameraShaker);
}

al::ISceneObj* al::getSceneObj(SceneObjId index)
{
    return al::getCurrentSceneObjHolder()->getObj(index);
}

void KinopioHouseScene::updatePlay()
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
}

void CounterHolder::update()
{
    if (mIsNoCounterCoin) return;
    mCounterCoinController->updateNerve();
}

CounterHolder* rp::getCounterHolder()
{
    return (CounterHolder*)al::getSceneObj(cSceneObjId_CounterHolder);
}

CommonLayoutHolder* rp::getCommonLayoutHolder()
{
    return (CommonLayoutHolder*)al::getSceneObj(cSceneObjId_CommonLayoutHolder);
}

void al::LiveActorKit::execute()
{
    al::ExecuteDirector* executeDirector = mExecuteDirector;
    if (!executeDirector) return;
    executeDirector->execute();
}

void al::finishCameraUpdate()
{
    al::Camera* camera = al::getCurrentCamera();
    camera->v7();
}

al::SceneAudio* al::getSceneAudio()
{
    return (al::SceneAudio*)al::getSceneObj(cSceneObjId_SceneAudio);
}

void al::CameraDirector::update()
{
    sead::Vector3f cameraUp;
    mCameraAreaUpdater->update();
    if (mIsRequestReset) {
        mInterpole->reset();
        mDashAngleTuner->reset();
        mPropellerCamera->reset();
        mRotator->reset();
        mIsRequestReset = false;
    }
    al::Camera* camera = al::getCurrentCamera();
    al::Camera* camera2 = al::getCurrentCamera();
    camera2->calc();
    sead::LookAtCamera lookAtCamera;
    al::calcLookAtCamera(camera, &lookAtCamera);
    if (mInterpole->isActive()) mInterpole->update(&lookAtCamera);
    sead::LookAtCamera* baseLookAtCamera = mBaseLookAtCamera;
    copyMatrix(&baseLookAtCamera->mMatrix, &lookAtCamera.mMatrix);
    baseLookAtCamera->mPos = lookAtCamera.mPos;
    baseLookAtCamera->mAt = lookAtCamera.mAt;
    baseLookAtCamera->mUp = lookAtCamera.mUp;
    sead::LookAtCamera* baseLookAtCamera2 = mBaseLookAtCamera;
    baseLookAtCamera2->doUpdateMatrix(&baseLookAtCamera2->mMatrix);
    mDashAngleTuner->update(&lookAtCamera, camera->mDashAngleTunerParam);
    mPropellerCamera->update(&lookAtCamera, (bool*)camera->unk44);
    mRotator->update(&lookAtCamera, camera->mRotatorParam);
    mWaver->update(&lookAtCamera);
    sead::LookAtCamera* lookAtCamera2 = mLookAtCamera;
    lookAtCamera2->mPos = lookAtCamera.mPos;
    sead::LookAtCamera* lookAtCamera3 = mLookAtCamera;
    lookAtCamera3->mAt = lookAtCamera.mAt;
    cameraUp = lookAtCamera.mUp;
    sead::LookAtCamera* lookAtCamera4 = mLookAtCamera;
    al::correctCameraUp(&cameraUp, &lookAtCamera4->mPos, &lookAtCamera4->mAt);
    sead::LookAtCamera* lookAtCamera5 = mLookAtCamera;
    lookAtCamera5->mUp = cameraUp;
    f32 x58 = lookAtCamera5->mUp.normalize();
    sead::LookAtCamera* lookAtCamera6 = mLookAtCamera;
    lookAtCamera6->doUpdateMatrix(&lookAtCamera6->mMatrix);
    updateProjection();
    mIsCameraStarted = false;
}

void al::makeMtxFrontUpPos(sead::Matrix34f* mtx, const sead::Vector3f& front, const sead::Vector3f& up, const sead::Vector3f& pos)
{
    al::makeMtxFrontUp(mtx, front, up);
    mtx->m[0][3] = pos.x;
    mtx->m[1][3] = pos.y;
    mtx->m[2][3] = pos.z;
}

f32 al::calcClosestSegmentPoint(sead::Vector3f* out, const sead::Vector3f& pos, const sead::Vector3f& start, const sead::Vector3f& end)
{
    sead::Vector3f segment;
    segment = end;
    segment.setSub(segment, start);
    f32 x5 = segment.x;
    f32 y = segment.y;
    f32 z = segment.z;
    f32 rate = (pos.x * x5 + pos.y * y + pos.z * z - (start.x * x5 + start.y * y + start.z * z)) / (x5 * x5 + y * y + z * z);
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    segment.setMul(segment, rate);
    *out = start;
    out->setAdd(*out, segment);
    return rate;
}

void al::validateHitSensors(al::LiveActor* actor)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    if (!hitSensorKeeper) return;
    hitSensorKeeper->validate();
}
