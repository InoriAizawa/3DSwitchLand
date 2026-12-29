#include "Enemy/StereoCamera.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Enemy/PackunInk.hpp"
#include "Enemy/PackunInkBullet.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/InkOnScreen.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/PackunInkBulletNrvDisappear.hpp"
#include "Library/Nerve/PackunInkBulletNrvFly.hpp"
#include "Library/Nerve/PackunInkBulletNrvFlyToTarget.hpp"
#include "Library/Nerve/PackunInkBulletNrvHitScreen.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PackunInkBulletNrvFlyToTarget::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f nextTrans;
    sead::Vector3f vector4;
    sead::Vector3f up;
    sead::Vector3f lineTrans;
    sead::Vector3f vector3;
    f32 arcCoefB;
    f32 arcCoefA;
    sead::Vector3f vector2;
    sead::Vector3f targetOffset;
    sead::Vector3f trans;
    sead::Vector3f flyDir;
    sead::Vector3f upDir;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    PackunInkBullet* host = (PackunInkBullet*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appear");
        al::setTrans(host, host->mStartTrans);
    }
    if (al::isActionEnd(host)) al::tryStartAction(host, "FlyWait");
    sead::Vector3f* vector3f = &al::getVelocity(host);
    f32 x21 = vector3f->x;
    f32 y = vector3f->y;
    flyDir.z = vector3f->z;
    flyDir.x = x21;
    flyDir.y = y;
    f32 rate = al::calcNerveRate(host, 0, host->mTargetStep);
    if (rate < 0.8f && !al::normalizeOrZero(&flyDir)) {
        sead::Vector3f* vector3f2 = &al::getGravity(host);
        f32 x34 = -vector3f2->y;
        f32 x35 = -vector3f2->z;
        up.x = -vector3f2->x;
        up.y = x34;
        up.z = x35;
        if (al::isParallelDirection(flyDir, up, 0.01f)) up = sead::Vector3f::ez;
        al::makeQuatFrontUp(al::getQuatPtr(host), flyDir, up);
    }
    sead::Vector3f* vector3f3 = &al::getTrans(host);
    f32 x47 = vector3f3->x;
    f32 y2 = vector3f3->y;
    trans.z = vector3f3->z;
    trans.x = x47;
    trans.y = y2;
    vector2 = *&sead::Vector3f::zero;
    targetOffset = host->mTargetTrans;
    targetOffset.setSub(targetOffset, host->mStartTrans);
    al::calcJumpArcCoef(&arcCoefA, &arcCoefB, host->mJumpHeight, 0.0f);
    f32 height = rate * rate * arcCoefA + rate * arcCoefB;
    vector.setMul(targetOffset, rate);
    vector5 = vector;
    vector4.setAdd(host->mStartTrans, vector5);
    lineTrans = vector4;
    sead::Vector3f* vector3f4 = &al::getGravity(host);
    f32 x68 = -vector3f4->z;
    f32 x69 = -vector3f4->y;
    upDir.x = -vector3f4->x;
    upDir.y = x69;
    upDir.z = x68;
    vector6.setMul(upDir, height);
    vector3 = vector6;
    vector7.setAdd(lineTrans, vector3);
    nextTrans = vector7;
    vector8.setSub(nextTrans, trans);
    velocity = vector8;
    al::setVelocity(host, velocity);
    if (!host->isHitScreen(al::getTrans(host))) {
        if (!al::isGreaterStep(host, host->mTargetStep)) {
            al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvInkFlying", 2);
            return;
        }
        if (!rp::isInUpperScreen(al::getTrans(host))) {
            host->kill();
            return;
        }
    }
    al::setNerve(host, &sPackunInkBulletNrvHitScreen);
}

bool PackunInkBullet::isHitScreen(const sead::Vector3f& trans)
{
    sead::Vector3f lookDir;
    sead::Vector3f cameraPos;
    sead::Vector3f cameraToTrans;
    f32 screenDepth;
    s32 isHit;
    sead::Vector3f* vector3f = al::getSceneCameraPos();
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    cameraPos.z = vector3f->z;
    cameraPos.x = x;
    cameraPos.y = y;
    al::calcCameraLookDir(&lookDir);
    cameraToTrans.setSub(trans, cameraPos);
    f32 depth = lookDir.x * cameraToTrans.x + lookDir.y * cameraToTrans.y + lookDir.z * cameraToTrans.z;
    if (rp::isInUpperScreen(trans) && depth > 0.0f) {
        if (mIsShootToTarget) {
            screenDepth = 400.0f;
        } else {
            screenDepth = al::getSceneCameraDepthLevel() + -50.0f;
        }
        if (screenDepth > depth) {
            isHit = 1;
            return isHit;
        }
    }
    isHit = 0;
    return isHit;
}

void PackunInkBullet::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PackunInkBullet", NULL);
    al::initNerve(this, &sPackunInkBulletNrvFly, 0);
    InkOnScreen* p = new InkOnScreen("\203\103\203\112\203\130\203\176" /* イカスミ */);
    mInkOnScreen = p;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)p, info);
    makeActorDead();
}

void PackunInkBulletNrvFly::execute(al::NerveKeeper* a1)
{
    sead::Vector3f gravityAccel;
    sead::Vector3f up;
    sead::Vector3f vector2;
    sead::Vector3f startVelocity;
    sead::Vector3f flyDir;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    PackunInkBullet* host = (PackunInkBullet*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Appear");
        vector.setMul(host->mDir, host->mSpeed);
        y = vector.y;
        z = vector.z;
        startVelocity.x = vector.x;
        startVelocity.y = y;
        startVelocity.z = z;
        al::setVelocity(host, startVelocity);
    }
    if (al::isActionEnd(host)) al::tryStartAction(host, "FlyWait");
    sead::Vector3f* vector3f = &al::getVelocity(host);
    f32 x28 = vector3f->x;
    f32 y2 = vector3f->y;
    flyDir.z = vector3f->z;
    flyDir.x = x28;
    flyDir.y = y2;
    if (!al::normalizeOrZero(&flyDir)) {
        sead::Vector3f* vector3f2 = &al::getGravity(host);
        f32 x37 = -vector3f2->y;
        f32 x38 = -vector3f2->z;
        up.x = -vector3f2->x;
        up.y = x37;
        up.z = x38;
        if (al::isParallelDirection(flyDir, up, 0.01f)) up = sead::Vector3f::ez;
        al::makeQuatFrontUp(al::getQuatPtr(host), flyDir, up);
    }
    vector2.setMul(al::getGravity(host), 2.4f);
    gravityAccel = vector2;
    al::addVelocity(host, gravityAccel);
    al::scaleVelocity(host, 0.98f);
    if (host->isHitScreen(al::getTrans(host))) {
        al::setNerve(host, &sPackunInkBulletNrvHitScreen);
        return;
    }
    if (al::isGreaterStep(host, host->mFlyStep) || al::isOnGround(host, 0)) al::setNerve(host, &sPackunInkBulletNrvDisappear);
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvInkFlying", 2);
}

PackunInkBullet::PackunInkBullet(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSpeed = 10.0f;
    f32 y = sead::Vector3f::ez.y;
    f32 z = sead::Vector3f::ez.z;
    mDir.x = sead::Vector3f::ez.x;
    mDir.y = y;
    mDir.z = z;
    mFlyStep = 0x2D;
    mInkStep = 0x96;
    mIsShootToTarget = true;
    mTargetStep = 0x5A;
    mStartTrans = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mTargetTrans.z = sead::Vector3f::zero.z;
    mTargetTrans.x = x5;
    mTargetTrans.y = y2;
    mJumpHeight = 350.0f;
}

f32 al::getSceneCameraDepthLevel()
{
    return ((sead::StereoCamera*)field<s32>(al::getSceneObj(cSceneObjId_CameraDirector), 0x10))->getDepthLevel();
}

void PackunInkBulletNrvDisappear::execute(al::NerveKeeper* a1)
{
    PackunInkBullet* host = (PackunInkBullet*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "DisAppear");
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void PackunInkBulletNrvHitScreen::execute(al::NerveKeeper* a1)
{
    PackunInkBullet* host = (PackunInkBullet*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "DisAppear");
        InkOnScreen* inkOnScreen = host->mInkOnScreen;
        inkOnScreen->appear();
    }
    if (!al::isActionEnd(host)) return;
    host->kill();
}

f32 sead::StereoCamera::getDepthLevel()
{
    return mStereoCamera.mDepthLevel;
}
