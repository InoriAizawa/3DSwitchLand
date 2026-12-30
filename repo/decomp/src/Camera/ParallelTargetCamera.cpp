#include "Camera/ParallelTargetCamera.hpp"

#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void ParallelTargetCamera::setTargetPos(sead::Vector3f* targetPos)
{
    mTargetPos = targetPos;
}

void ParallelTargetCamera::calc()
{
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f cameraPos;
    sead::Vector3f vector2;
    sead::Vector3f limitMin;
    sead::Vector3f cameraToLookAt;
    sead::Vector3f lookAt;
    sead::Vector3f offset;
    sead::Vector3f boxMin;
    sead::Vector3f boxMax;
    sead::Vector3f vector;
    f32 z;
    f32 x;
    f32 y;
    f32 upOffset = mUpOffset;
    offset.x = 0.0f;
    offset.y = upOffset;
    offset.z = 0.0f;
    x = 1.0f - mTargetLookRate;
    vector.setMul(rp::getPlayerPos(), x);
    vector2 = vector;
    vector4.setMul(*mTargetPos, mTargetLookRate);
    vector3 = vector4;
    vector5.setAdd(vector2, vector3);
    lookAt = vector5;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    lookAt.z = vector3f->z;
    lookAt.setAdd(lookAt, offset);
    cameraPos.x = 0.0f;
    cameraPos.y = 0.0f;
    cameraPos.z = 0.0f;
    al::calcCameraPos(&cameraPos, lookAt, mDistance, mAngleV, 0.0f);
    mVerticalAbsorber->update(&lookAt, &cameraPos);
    z = unk8.z;
    f32 targetEdgeZ = mTargetPos->z + mTargetRadius;
    limitMin = mLimitBoxMin;
    if (mLimitBoxMin.z < targetEdgeZ - z) limitMin.z = targetEdgeZ - z;
    f32 z2 = mLimitBoxMax.z;
    if (z2 < targetEdgeZ - z) limitMin.z = z2;
    vector6.setSub(lookAt, cameraPos);
    cameraToLookAt = vector6;
    mPosition = cameraPos;
    vector7.setAdd(mLimitBoxMax, unk8);
    boxMax = vector7;
    vector8.setAdd(limitMin, unk8);
    boxMin = vector8;
    al::clampVec3f(&mPosition, boxMin, boxMax);
    vector9.setAdd(mPosition, cameraToLookAt);
    y = vector9.y;
    f32 z3 = vector9.z;
    mLookAt.x = vector9.x;
    mLookAt.y = y;
    mLookAt.z = z3;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}

void ParallelTargetCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mDistance, "Distance");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mTargetRadius, "TargetRadius");
    iter->tryGetFloatByKey(&mTargetLookRate, "TargetLookRate");
    al::tryGetByamlV3f(&mLimitBoxMin, *iter, "LimitBoxMin");
    al::tryGetByamlV3f(&mLimitBoxMax, *iter, "LimitBoxMax");
    mVerticalAbsorber->load(*iter);
}

ParallelTargetCamera::ParallelTargetCamera(const char* name)
    : al::Camera(name)
{
    mVerticalAbsorber = NULL;
    mDistance = 800.0f;
    mAngleV = 20.0f;
    mUpOffset = 150.0f;
    mTargetRadius = 800.0f;
    mTargetLookRate = 0.3f;
    mLimitBoxMin.x = -3.40282347e38f;
    mLimitBoxMin.y = -3.40282347e38f;
    mLimitBoxMin.z = -3.40282347e38f;
    mLimitBoxMax.x = 3.40282347e38f;
    mLimitBoxMax.y = 3.40282347e38f;
    mLimitBoxMax.z = 3.40282347e38f;
    mTargetPos = NULL;
    mVerticalAbsorber = new al::CameraVerticalAbsorber();
}
