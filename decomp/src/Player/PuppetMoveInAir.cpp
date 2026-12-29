#include "Player/PuppetMoveInAir.hpp"

#include "Camera/ActiveCamera.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraSwitcherEnd.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void rp::movePuppetInAir(PlayerBindPuppet* puppet)
{
    PlayerCollision* collision = puppet->getCollision();
    collision->moveInAir();
}

void multiplyQuat(sead::Quatf* out, sead::Quatf* a, sead::Quatf* b)
{
    f32 bX = b->x;
    f32 bY = b->y;
    f32 bZ = b->z;
    f32 aW = a->w;
    f32 bW = b->w;
    f32 aZ = a->z;
    f32 aX = a->x;
    f32 aY = a->y;
    out->x = aW * bX + aX * bW + aY * bZ - aZ * bY;
    out->y = aW * bY - aX * bZ + aY * bW + aZ * bX;
    out->z = aW * bZ + aX * bY - aY * bX + aZ * bW;
    out->w = aW * bW - aX * bX - aY * bY - aZ * bZ;
}

void al::startCamera(al::CameraTicket* ticket)
{
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    cameraDirector->mSwitcher->start(ticket);
}

bool al::isActiveCamera(al::CameraTicket* ticket)
{
    s32 isActive;
    if (al::getCurrentCameraTicket() == ticket) {
        isActive = 1;
    } else {
        isActive = 0;
    }
    return isActive;
}

sead::Vector3f& rp::getPuppetUp(PlayerBindPuppet* puppet)
{
    return puppet->getUp();
}

void al::showModel(al::LiveActor* actor)
{
    if (!actor->mFlags.mIsDead && !actor->mFlags.mIsClipped) {
        al::ModelKeeper* modelKeeper = actor->mModelKeeper;
        if (modelKeeper) modelKeeper->show();
        if (actor->mShadowKeeper && !actor->mFlags.mIsHideShadow) al::validateShadow(actor);
        alActorSystemFunction::addToExecutorDraw(actor);
    }
    actor->mFlags.mIsHideModel = false;
}

void al::endCamera(al::CameraTicket* ticket)
{
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    cameraDirector->mSwitcher->end(ticket);
}

void rp::startPuppetUpperPunchTimer(PlayerBindPuppet* puppet, s32 frameNum)
{
    puppet->startUpperPunchTimer(frameNum);
}

void rp::setPuppetQuat(PlayerBindPuppet* puppet, const sead::Quatf& quat)
{
    sead::Vector3f up;
    sead::Vector3f front;
    al::calcUpDirByQuat(&up, quat);
    al::calcFrontDirByQuat(&front, quat);
    puppet->setUp(up);
    puppet->setFront(front);
}

void rp::sendPuppetMsg59(PlayerBindPuppet* puppet)
{
    puppet->damage();
}

bool al::isMsg59(u32 msg)
{
    return (s32)msg == 0x3B ? 1 : 0;
}

void rp::stopTimeLimitCounter()
{
    bool isExist = al::isExistSceneObj(cSceneObjId_CounterTimeLimit);
    if (isExist) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
        al::LiveActor* counter = iSceneObj ? (al::LiveActor*)((u8*)iSceneObj + -0x30) : (al::LiveActor*)iSceneObj;
        bool isStop = al::isNerve(counter, &sCounterTimeLimitNrvStop);
        if (!isStop) al::setNerve(counter, &sCounterTimeLimitNrvStop);
    }
}

bool al::isMsg54(u32 msg)
{
    return (s32)msg == 0x36 ? 1 : 0;
}

bool al::normalizeOrDirZ(sead::Vector3f* vec)
{
    bool isZero = al::normalizeOrZero(vec);
    if (isZero) {
        *vec = *&sead::Vector3f::ez;
        isZero = true;
    }
    return isZero;
}
