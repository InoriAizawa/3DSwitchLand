#include "Camera/ParallelVersusCamera.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void ParallelVersusCamera::setTargetPos(sead::Vector3f* targetPos)
{
    mTargetPos = targetPos;
}

void ParallelVersusCamera::calc()
{
    sead::Vector3f vector22;
    sead::Vector3f vector21;
    sead::Vector3f vector20;
    sead::Vector3f vector19;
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
    sead::Vector3f cameraPos;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f lookAt;
    sead::Vector3f vector4;
    sead::Vector3f sideDir;
    sead::Vector3f offset;
    sead::Vector3f playerToTarget;
    sead::Vector3f cameraToLookAt;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    f32 x4 = cosF(mSideDegree * 0.017453292f);
    f32 x5 = sinF(mSideDegree * 0.017453292f);
    sideDir.x = x4;
    sideDir.y = 0.0f;
    sideDir.z = x5;
    vector5.setMul(sideDir, mSideOffset);
    y = vector5.y;
    z = vector5.z;
    vector7.x = vector5.x;
    vector7.y = y;
    vector7.z = z;
    vector10.setMul(sead::Vector3f::ey, mUpOffset);
    vector8 = vector10;
    vector14.setAdd(vector7, vector8);
    offset = vector14;
    sead::Vector3f* targetPos = mTargetPos;
    vector16.setSub(*targetPos, rp::getPlayerPos());
    playerToTarget = vector16;
    al::parallelizeVec(&vector6, sideDir, playerToTarget);
    vector6.setAdd(vector6, rp::getPlayerPos());
    vector17.setMul(rp::getPlayerPos(), 0.5f);
    f32 y2 = vector17.y;
    f32 z2 = vector17.z;
    vector11.x = vector17.x;
    vector11.y = y2;
    vector11.z = z2;
    vector18.setMul(vector6, 0.5f);
    vector12 = vector18;
    vector19.setAdd(vector11, vector12);
    f32 x41 = vector19.x;
    f32 y3 = vector19.y;
    f32 z3 = vector19.z;
    lookAt.x = x41;
    lookAt.y = y3;
    lookAt.z = z3;
    lookAt.setAdd(lookAt, offset);
    f32 x46 = vector6.x - x41;
    f32 x47 = vector6.y - y3;
    f32 x48 = vector6.z - z3;
    f32 distance = tanF((90.0f - mFovyVersus) * 0.017453292f) * __builtin_sqrtf(x46 * x46 + x47 * x47 + x48 * x48);
    if (!(mDistanceMax < distance)) {
        f32 distanceMin = mDistanceMin;
        if (!(distance > distanceMin)) distance = distanceMin;
    } else {
        f32 x52 = tanF((90.0f - mFovyVersus) * 0.017453292f);
        f32 maxHalfWidth = mDistanceMax / x52;
        vector.setSub(vector6, rp::getPlayerPos());
        vector3 = vector;
        al::normalize(&vector2, vector3);
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        vector9.setMul(vector2, maxHalfWidth);
        f32 y4 = vector9.y;
        f32 z4 = vector9.z;
        vector20.x = vector9.x;
        vector20.y = y4;
        vector20.z = z4;
        vector13.setAdd(*vector3f, vector20);
        vector4 = vector13;
        vector15.setAdd(vector4, offset);
        lookAt = vector15;
        distance = mDistanceMax;
    }
    cameraPos.x = 0.0f;
    cameraPos.y = 0.0f;
    cameraPos.z = 0.0f;
    al::calcCameraPos(&cameraPos, lookAt, distance, mAngleV, mAngleH);
    mVerticalAbsorber->update(&lookAt, &cameraPos);
    vector21.setSub(lookAt, cameraPos);
    f32 y5 = vector21.y;
    f32 z5 = vector21.z;
    cameraToLookAt.x = vector21.x;
    cameraToLookAt.y = y5;
    cameraToLookAt.z = z5;
    f32 angleH = mAngleH;
    if (angleH != 0.0f) {
        if (bits(angleH) + (s32)(s32)0xC0000000 == 0x2B40000) {
            f32 minX = mTargetPos->x + mPushDistance;
            mPosition = cameraPos;
            if (mPosition.x < minX) mPosition.x = minX;
        }
    } else {
        f32 minZ = mTargetPos->z + mPushDistance;
        mPosition = cameraPos;
        if (mPosition.z < minZ) mPosition.z = minZ;
    }
    vector22.setAdd(mPosition, cameraToLookAt);
    f32 y6 = vector22.y;
    f32 z6 = vector22.z;
    mLookAt.x = vector22.x;
    mLookAt.y = y6;
    mLookAt.z = z6;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}

void ParallelVersusCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mDistanceMin, "DistanceMin");
    iter->tryGetFloatByKey(&mDistanceMax, "DistanceMax");
    iter->tryGetFloatByKey(&mFovyVersus, "FovyVersus");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetFloatByKey(&mAngleH, "AngleH");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mSideOffset, "SideOffset");
    iter->tryGetFloatByKey(&mSideDegree, "SideDegree");
    iter->tryGetFloatByKey(&mPushDistance, "PushDistance");
    mVerticalAbsorber->load(*iter);
}

ParallelVersusCamera::ParallelVersusCamera(const char* name)
    : al::Camera(name)
{
    mVerticalAbsorber = NULL;
    mAngleH = 0.0f;
    mUpOffset = 150.0f;
    mSideOffset = 0.0f;
    mSideDegree = 0.0f;
    mPushDistance = 600.0f;
    mDistanceMin = 800.0f;
    mDistanceMax = 1600.0f;
    mFovyVersus = 30.0f;
    mAngleV = 20.0f;
    mTargetPos = NULL;
    mVerticalAbsorber = new al::CameraVerticalAbsorber();
}
