#include "Camera/RailCamera.hpp"

#include "Camera/CameraShakeMiddle.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraRailInit.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

sead::Vector3f& al::getCurrentLookAtPos()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    return *(sead::Vector3f*)(field<s32>(iSceneObj, 0x8) + 64);
}

void RailCamera::v7()
{
    f32 speed = mSpeed;
    if (speed == 0.0f || (speed > 0.0f && mIsShakeBeforeStart && mShakeStep < 0x3C)) return;
    mRailKeeper->mRailRider->mSpeed = speed;
    mRailKeeper->mRailRider->move();
}

static f32 calcDistance(const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 z = a.z - b.z;
    return __builtin_sqrtf(x * x + y * y + z * z);
}

void RailCamera::calcNearestRailPos(sead::Vector3f* outPos)
{
    const f32 cInterval = 10.0f;
    const s32 cSearchNum = 10;

    s32 currentIndex = (s32)(mRailKeeper->mRailRider->mCoord * 0.1f);
    s32 index = currentIndex - cSearchNum;
    s32 endIndex = currentIndex + cSearchNum;
    s32 lastIndex = (s32)(mRailKeeper->mRail->getTotalLength() * 0.1f);
    if (index < 0) index = 0;
    if (endIndex >= lastIndex) endIndex = lastIndex;

    f32 nearestIndex = currentIndex;
    sead::Vector3f nearestPos = sead::Vector3f::zero;
    mRailKeeper->mRail->calcPos(&nearestPos, nearestIndex * cInterval);
    f32 nearestDistance = calcDistance(nearestPos, rp::getPlayerPos());
    for (; index < endIndex; index++) {
        sead::Vector3f pos = sead::Vector3f::zero;
        mRailKeeper->mRail->calcPos(&pos, index * cInterval);
        f32 distance = calcDistance(pos, rp::getPlayerPos());
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = index;
            nearestPos = pos;
        }
    }

    mRailKeeper->mRailRider->setCoord(nearestIndex * cInterval);
    *outPos = mRailKeeper->mRailRider->mPosition;
}

void RailCamera::v3()
{
    al::RailRider* railRider = mRailKeeper->mRailRider;
    if (mSpeed > 0.0f && railRider->isReachedEdge()) return;
    bool isCalcStartPosUseLookAtPos = mIsCalcStartPosUseLookAtPos;
    mShakeStep = 0;
    if (!isCalcStartPosUseLookAtPos) {
        railRider->setCoord(mRailKeeper->calcNearestCoord(rp::getPlayerPos()));
        return;
    }
    sead::Vector3f* vector3f = &al::getCurrentLookAtPos();
    f32 x11 = mRailKeeper->calcNearestCoord(*vector3f);
    railRider->setCoord(x11 + mSpeed);
}

void RailCamera::calc()
{
    sead::Vector3f temp8;
    sead::Vector3f temp7;
    sead::Vector3f temp6;
    sead::Vector3f temp5;
    sead::Vector3f temp4;
    sead::Vector3f addend3;
    sead::Vector3f vector6;
    sead::Vector3f temp3;
    sead::Vector3f addend2;
    sead::Vector3f vector5;
    sead::Vector3f lookAt;
    sead::Vector3f cameraPos;
    sead::Vector3f temp2;
    sead::Vector3f vector4;
    sead::Vector3f addend;
    sead::Vector3f vector3;
    sead::Vector3f sideOffset;
    sead::Vector3f sideDir;
    sead::Vector3f temp;
    f32 y;
    f32 rate;
    f32 z;
    if (mSpeed > 0.0f && mIsShakeBeforeStart && mShakeStep < 0x3C) {
        rp::startCameraShakeMiddle();
        mShakeStep++;
    }
    lookAt = *&sead::Vector3f::zero;
    if (!(mSpeed > 0.0f)) {
        calcNearestRailPos(&lookAt);
    } else {
        al::RailRider* railRider = mRailKeeper->mRailRider;
        f32 x7 = railRider->mPosition.x;
        y = railRider->mPosition.y;
        lookAt.z = railRider->mPosition.z;
        lookAt.x = x7;
        lookAt.y = y;
    }
    f32 x11 = cosF(mSideDegree * 0.017453292f);
    f32 x12 = sinF(mSideDegree * 0.017453292f);
    sideDir.x = x11;
    sideDir.y = 0.0f;
    sideDir.z = x12;
    sideOffset.setMul(sideDir, mSideOffset);
    vector3 = sideOffset;
    temp.setMul(sead::Vector3f::ey, mUpOffset);
    vector4 = temp;
    temp2.setAdd(vector3, vector4);
    addend = temp2;
    lookAt.setAdd(lookAt, addend);
    cameraPos = *&sead::Vector3f::zero;
    al::calcCameraPos(&cameraPos, lookAt, mDistance, mAngleV, mAngleH);
    if (!al::isCameraStarted()) {
        rate = 0.2f;
    } else {
        rate = 1.0f;
    }
    f32 keepRate = 1.0f - rate;
    temp3.setMul(cameraPos, rate);
    vector5 = temp3;
    temp4.setMul(mPosition, keepRate);
    addend2 = temp4;
    temp5.setAdd(vector5, addend2);
    f32 y2 = temp5.y;
    z = temp5.z;
    mPosition.x = temp5.x;
    mPosition.y = y2;
    mPosition.z = z;
    temp6.setMul(lookAt, rate);
    vector6 = temp6;
    temp7.setMul(mLookAt, keepRate);
    addend3 = temp7;
    temp8.setAdd(vector6, addend3);
    f32 y3 = temp8.y;
    f32 z2 = temp8.z;
    mLookAt.x = temp8.x;
    mLookAt.y = y3;
    mLookAt.z = z2;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}

void RailCamera::loadRail(const al::ByamlIter& rails)
{
    al::initCameraRail(&mRailKeeper, &mSpeed, &mIsShakeBeforeStart, rails, mRailId);
}

void RailCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetIntByKey(&mRailId, "RailId");
    iter->tryGetFloatByKey(&mDistance, "Distance");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetFloatByKey(&mAngleH, "AngleH");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mSideOffset, "SideOffset");
    iter->tryGetFloatByKey(&mSideDegree, "SideDegree");
    iter->tryGetBoolByKey(&mIsCalcStartPosUseLookAtPos, "IsCalcStartPosUseLookAtPos");
}

RailCamera::RailCamera(const char* name)
    : al::Camera(name)
{
    mRailKeeper = NULL;
    mRailId = -1;
    mSpeed = 0.0f;
    mDistance = 500.0f;
    mAngleV = 20.0f;
    mAngleH = 0.0f;
    mUpOffset = 0.0f;
    mSideOffset = 0.0f;
    mSideDegree = 0.0f;
    mIsCalcStartPosUseLookAtPos = false;
    mIsShakeBeforeStart = false;
    mShakeStep = 0;
}
