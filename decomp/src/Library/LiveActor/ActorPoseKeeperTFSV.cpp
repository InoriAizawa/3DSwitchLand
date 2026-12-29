#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"

#include "Library/LiveActor/ActorPoseKeeperTFSVTypes.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

sead::Quatf* al::ActorPoseKeeperTFSV::getQuatPtr()
{
    return NULL;
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getRotatePtr()
{
    return NULL;
}

void al::ActorPoseKeeperTFSV::copyPose(al::ActorPoseKeeperBase* other)
{
    sead::Matrix34f matrix;
    makeIdentity(&matrix);
    vcall<void>(other, 0x40, (s32)&matrix);
    updatePoseMtx(&matrix);
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getFrontPtr()
{
    return &mFront;
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getScalePtr()
{
    return &mScale;
}

void al::ActorPoseKeeperTFSV::updatePoseMtx(sead::Matrix34f* mtx)
{
    mFront.x = mtx->m[0][2];
    mFront.y = mtx->m[1][2];
    mFront.z = mtx->m[2][2];
    mTrans.x = mtx->m[0][3];
    mTrans.y = mtx->m[1][3];
    mTrans.z = mtx->m[2][3];
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getVelocityPtr()
{
    return &mVelocity;
}

void al::ActorPoseKeeperTFSV::updatePoseRotate(const sead::Vector3f& rotate)
{
    sead::Quatf quatf;
    makeQuat(&quatf, rotate.x * 0.017453292f, rotate.y * 0.017453292f, rotate.z * 0.017453292f);
    al::calcFrontDirByQuat(&mFront, quatf);
}

al::ActorPoseKeeperTFSV::ActorPoseKeeperTFSV()
{
    mTrans.x = 0.0f;
    mTrans.y = 0.0f;
    mTrans.z = 0.0f;
    mFront = *&sead::Vector3f::ez;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void al::ActorPoseKeeperTFSV::updatePoseQuat(const sead::Quatf& quat)
{
    al::calcFrontDirByQuat(&mFront, quat);
}

void al::calcFrontDirByQuat(sead::Vector3f* frontDir, const sead::Quatf& quat)
{
    f32 x = quat.x;
    f32 y = quat.y;
    f32 z = quat.z;
    f32 w = quat.w;
    frontDir->z = 1.0f - 2.0f * (x * x) - 2.0f * (y * y);
    frontDir->x = x * z * 2.0f + 2.0f * (w * y);
    frontDir->y = y * z * 2.0f - 2.0f * (w * x);
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getGravity()
{
    return &sDefaultGravity;
}

sead::Quatf* al::ActorPoseKeeperTFSV::getQuat()
{
    return &sead::Quatf::unit;
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getRotate()
{
    return (sead::Vector3f*)&sead::Vector3f::zero;
}

void al::ActorPoseKeeperTFSV::calcBaseMtx(sead::Matrix34f* mtx)
{
    sead::Vector3f vector;
    sead::Vector3f* gravity = getGravity();
    f32 x = -gravity->y;
    f32 x2 = -gravity->z;
    vector.x = -gravity->x;
    vector.y = x;
    vector.z = x2;
    al::makeMtxFrontUpPos(mtx, mFront, vector, mTrans);
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getVelocity()
{
    return &mVelocity;
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getFront()
{
    return &mFront;
}

sead::Vector3f* al::ActorPoseKeeperTFSV::getScale()
{
    return &mScale;
}
