#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorPoseKeeperTQSVTypes.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Vector3f* al::ActorPoseKeeperTQSV::getFrontPtr()
{
    return NULL;
}

sead::Quatf* al::ActorPoseKeeperTQSV::getQuatPtr()
{
    return &mQuat;
}

sead::Vector3f* al::ActorPoseKeeperTQSV::getScalePtr()
{
    return &mScale;
}

void al::ActorPoseKeeperTQSV::updatePoseMtx(sead::Matrix34f* mtx)
{
    makeQuat(&mQuat, mtx);
    mTrans.x = mtx->m[0][3];
    mTrans.y = mtx->m[1][3];
    mTrans.z = mtx->m[2][3];
}

sead::Vector3f* al::ActorPoseKeeperTQSV::getVelocityPtr()
{
    return &mVelocity;
}

void al::ActorPoseKeeperTQSV::updatePoseQuat(const sead::Quatf& quat)
{
    mQuat.x = quat.x;
    mQuat.y = quat.y;
    mQuat.z = quat.z;
    mQuat.w = quat.w;
}

void al::ActorPoseKeeperTQSV::updatePoseRotate(const sead::Vector3f& rotate)
{
    makeQuat(&mQuat, rotate.x * 0.017453292f, rotate.y * 0.017453292f, rotate.z * 0.017453292f);
}

al::ActorPoseKeeperTQSV::ActorPoseKeeperTQSV()
{
    f32 x;
    mTrans.x = 0.0f;
    mTrans.y = 0.0f;
    mTrans.z = 0.0f;
    f32 s_00430504 = flt((s32)data_00430504);
    x = data_00430508;
    f32 courseMiniature = flt((s32)data_0043050C);
    mQuat.x = sead::Quatf::unit.x;
    mQuat.w = courseMiniature;
    mQuat.y = s_00430504;
    mQuat.z = x;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

sead::Vector3f* al::ActorPoseKeeperTQSV::getFront()
{
    return &sead::Vector3f::ez;
}

void al::ActorPoseKeeperTQSV::calcBaseMtx(sead::Matrix34f* mtx)
{
    f32 x = mQuat.x;
    f32 w = mQuat.w;
    f32 y = mQuat.y;
    f32 z = mQuat.z;
    f32 x2 = w * x * 2.0f;
    f32 x3 = y * y * 2.0f;
    f32 x4 = w * z * 2.0f;
    f32 x5 = x * y * 2.0f;
    f32 x6 = z * z * 2.0f;
    f32 x7 = x * z * 2.0f;
    f32 x8 = y * z * 2.0f;
    f32 x9 = w * y * 2.0f;
    f32 x10 = 1.0f - x * x * 2.0f;
    mtx->m[0][0] = 1.0f - x3 - x6;
    mtx->m[0][1] = x5 - x4;
    mtx->m[0][2] = x7 + x9;
    mtx->m[1][0] = x5 + x4;
    mtx->m[1][1] = x10 - x6;
    mtx->m[1][2] = x8 - x2;
    mtx->m[2][0] = x7 - x9;
    mtx->m[2][1] = x8 + x2;
    mtx->m[2][2] = x10 - x3;
    mtx->m[0][3] = mTrans.x;
    mtx->m[1][3] = mTrans.y;
    mtx->m[2][3] = mTrans.z;
}

sead::Vector3f* al::ActorPoseKeeperTQSV::getVelocity()
{
    return &mVelocity;
}

sead::Quatf* al::ActorPoseKeeperTQSV::getQuat()
{
    return &mQuat;
}

sead::Vector3f* al::ActorPoseKeeperTQSV::getScale()
{
    return &mScale;
}

// The same as 00334F08, the one that the game kept.
sead::Vector3f* al::ActorPoseKeeperTQSV::getRotate()
{
    return (sead::Vector3f*)&sead::Vector3f::zero;
}

// The same as 00334EE4, the one that the game kept.
sead::Vector3f* al::ActorPoseKeeperTQSV::getGravity()
{
    return &sDefaultGravity;
}

// The same as 001DB6DC, the one that the game kept.
sead::Vector3f* al::ActorPoseKeeperTQSV::getRotatePtr()
{
    return NULL;
}

// The same as 001DB6E4, the one that the game kept.
void al::ActorPoseKeeperTQSV::copyPose(al::ActorPoseKeeperBase* other)
{
    sead::Matrix34f matrix;
    makeIdentity(&matrix);
    vcall<void>(other, 0x40, (s32)&matrix);
    updatePoseMtx(&matrix);
}
