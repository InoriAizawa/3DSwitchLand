#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorPoseKeeperTRSVTypes.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Vector3f* al::ActorPoseKeeperTRSV::getScalePtr()
{
    return &mScale;
}

sead::Vector3f* al::ActorPoseKeeperTRSV::getRotatePtr()
{
    return &mRotate;
}

void al::ActorPoseKeeperTRSV::updatePoseMtx(sead::Matrix34f* mtx)
{
    f32 absM20 = mtx->m[2][0];
    f32 m2 = mtx->m[0][0];
    f32 m3 = mtx->m[1][0];
    f32 m20 = absM20;
    f32 m4 = mtx->m[2][1];
    f32 m5 = mtx->m[2][2];
    if (!(absM20 > 0.0f)) absM20 = -absM20;
    if (1.0f - absM20 >= 1.1920929e-7f) {
        mRotate.x = atan2F(m4, m5);
        mRotate.y = asinF(-m20);
        mRotate.z = atan2F(m3, m2);
    } else {
        f32 m6 = mtx->m[0][2];
        f32 m7 = mtx->m[0][1];
        mRotate.x = 0.0f;
        mRotate.y = m20 / absM20 * -1.5707964f;
        mRotate.z = atan2F(-m7, -(m20 * m6));
    }
    f32 degreeZ = mRotate.z * 57.295776f;
    f32 degreeY = mRotate.y * 57.295776f;
    mRotate.x *= 57.295776f;
    mRotate.y = degreeY;
    mRotate.z = degreeZ;
    mTrans.x = mtx->m[0][3];
    mTrans.y = mtx->m[1][3];
    mTrans.z = mtx->m[2][3];
}

sead::Vector3f* al::ActorPoseKeeperTRSV::getVelocityPtr()
{
    return &mVelocity;
}

void al::ActorPoseKeeperTRSV::updatePoseQuat(const sead::Quatf& quat)
{
    f32 z = quat.z;
    f32 x = quat.x;
    f32 y = quat.y;
    f32 w = quat.w;
    f32 m20 = (x * z - w * y) * 2.0f;
    f32 absM20 = m20;
    if (!(m20 > 0.0f)) absM20 = -absM20;
    if (1.0f - absM20 >= 1.1920929e-7f) {
        mRotate.x = atan2F((y * z + w * x) * 2.0f, w * w - x * x - y * y + z * z);
        mRotate.y = asinF(-m20);
        mRotate.z = atan2F((x * y + w * z) * 2.0f, w * w + x * x - y * y - z * z);
    } else {
        mRotate.x = 0.0f;
        mRotate.y = m20 / absM20 * -1.5707964f;
        mRotate.z = atan2F(-((x * y - w * z) * 2.0f), -(m20 * ((x * z + w * y) * 2.0f)));
    }
    f32 degreeZ = mRotate.z * 57.295776f;
    f32 degreeY = mRotate.y * 57.295776f;
    mRotate.x *= 57.295776f;
    mRotate.y = degreeY;
    mRotate.z = degreeZ;
}

void al::ActorPoseKeeperTRSV::updatePoseRotate(const sead::Vector3f& rotate)
{
    mRotate.x = rotate.x;
    mRotate.y = rotate.y;
    mRotate.z = rotate.z;
}

al::ActorPoseKeeperTRSV::ActorPoseKeeperTRSV()
{
    mTrans.x = 0.0f;
    mTrans.y = 0.0f;
    mTrans.z = 0.0f;
    mRotate.x = 0.0f;
    mRotate.y = 0.0f;
    mRotate.z = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void al::ActorPoseKeeperTRSV::calcBaseMtx(sead::Matrix34f* mtx)
{
    sead::Vector3f vector;
    sead::Vector3f* rotate = getRotate();
    f32 x = rotate->z * 0.017453292f;
    f32 x2 = rotate->y * 0.017453292f;
    vector.x = rotate->x * 0.017453292f;
    vector.y = x2;
    vector.z = x;
    al::makeMtxRT(mtx, vector, mTrans);
}

sead::Vector3f* al::ActorPoseKeeperTRSV::getVelocity()
{
    return &mVelocity;
}

sead::Vector3f* al::ActorPoseKeeperTRSV::getScale()
{
    return &mScale;
}

sead::Vector3f* al::ActorPoseKeeperTRSV::getRotate()
{
    return &mRotate;
}

// The same as 00334EFC, the one that the game kept.
sead::Vector3f* al::ActorPoseKeeperTRSV::getFront()
{
    return &sead::Vector3f::ez;
}

// The same as 00334EF0, the one that the game kept.
sead::Quatf* al::ActorPoseKeeperTRSV::getQuat()
{
    return &sead::Quatf::unit;
}

// The same as 00334EE4, the one that the game kept.
sead::Vector3f* al::ActorPoseKeeperTRSV::getGravity()
{
    return &sDefaultGravity;
}

// The same as 001DB6E4, the one that the game kept.
void al::ActorPoseKeeperTRSV::copyPose(al::ActorPoseKeeperBase* other)
{
    sead::Matrix34f matrix;
    makeIdentity(&matrix);
    vcall<void>(other, 0x40, (s32)&matrix);
    updatePoseMtx(&matrix);
}
