#include "Library/Camera/DemoTargetCamera.hpp"

#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::DemoTargetCamera::setTargetPos(sead::Vector3f* targetPos)
{
    mTargetPos = targetPos;
}

void al::DemoTargetCamera::calc()
{
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f cameraPos;
    sead::Vector3f playerTarget;
    sead::Vector3f toTarget;
    sead::Vector3f sideDir;
    sead::Vector3f target;
    sead::Vector3f lookOffset;
    sead::Vector3f cameraOffset;
    sead::Vector3f vector;
    f32 sideX = cosF(mSideDegree * 0.017453292f);
    f32 sideZ = sinF(mSideDegree * 0.017453292f);
    sideDir.x = sideX;
    sideDir.y = 0.0f;
    sideDir.z = sideZ;
    vector.setMul(sideDir, mSideOffset);
    vector2 = vector;
    vector4.setMul(sead::Vector3f::ey, mUpOffset);
    vector3 = vector4;
    vector7.setAdd(vector2, vector3);
    lookOffset = vector7;
    vector10.setMul(sideDir, mCameraOffset);
    vector5 = vector10;
    vector11.setMul(sead::Vector3f::ey, mUpOffset);
    vector6 = vector11;
    vector12.setAdd(vector5, vector6);
    cameraOffset = vector12;
    f32 playerRate = 1.0f - mTargetLookRate;
    vector13.setMul(rp::getPlayerPos(), playerRate);
    vector8 = vector13;
    vector14.setMul(*mTargetPos, mTargetLookRate);
    vector9 = vector14;
    vector15.setAdd(vector8, vector9);
    target = vector15;
    target.setAdd(target, lookOffset);
    cameraPos.x = 0.0f;
    cameraPos.y = 0.0f;
    cameraPos.z = 0.0f;
    vector16.setAdd(rp::getPlayerPos(), cameraOffset);
    playerTarget = vector16;
    al::calcCameraPos(&cameraPos, playerTarget, mDistance, mAngleV, mAngleH);
    vector17.setSub(target, cameraPos);
    toTarget = vector17;
    mPosition = cameraPos;
    vector18.setAdd(mPosition, toTarget);
    f32 lookAtX = vector18.x;
    f32 lookAtY = vector18.y;
    f32 lookAtZ = vector18.z;
    vector9.x = lookAtX;
    vector9.y = lookAtY;
    vector9.z = lookAtZ;
    mLookAt.x = lookAtX;
    mLookAt.y = lookAtY;
    mLookAt.z = lookAtZ;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}

void al::DemoTargetCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mDistance, "Distance");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetFloatByKey(&mAngleH, "AngleH");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mSideOffset, "SideOffset");
    iter->tryGetFloatByKey(&mSideDegree, "SideDegree");
    iter->tryGetFloatByKey(&mCameraOffset, "CameraOffset");
    iter->tryGetFloatByKey(&mTargetLookRate, "TargetLookRate");
}

al::DemoTargetCamera::DemoTargetCamera(const char* name)
    : al::Camera(name)
{
    mUpOffset = 150.0f;
    mTargetLookRate = 0.3f;
    mDistance = 800.0f;
    mAngleV = 20.0f;
    mAngleH = 0.0f;
    mSideOffset = 0.0f;
    mSideDegree = 0.0f;
    mCameraOffset = 0.0f;
    mTargetPos = NULL;
}
