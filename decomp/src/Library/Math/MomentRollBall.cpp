#include "Library/Math/MomentRollBall.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorVelocityLimit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::makeMtxRT(sead::Matrix34f* out, const sead::Vector3f& rotate, const sead::Vector3f& trans)
{
    f32 sinX = sinF(rotate.x);
    f32 sinY = sinF(rotate.y);
    f32 sinZ = sinF(rotate.z);
    f32 cosX = cosF(rotate.x);
    f32 cosY = cosF(rotate.y);
    f32 cosZ = cosF(rotate.z);
    out->m[0][0] = cosY * cosZ;
    out->m[1][0] = cosY * sinZ;
    out->m[2][0] = -sinY;
    out->m[0][1] = sinX * sinY * cosZ - cosX * sinZ;
    out->m[1][1] = cosX * cosZ + sinX * sinY * sinZ;
    out->m[2][1] = sinX * cosY;
    out->m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
    out->m[1][2] = sinY * (cosX * sinZ) - sinX * cosZ;
    out->m[2][2] = cosX * cosY;
    out->m[0][3] = trans.x;
    out->m[1][3] = trans.y;
    out->m[2][3] = trans.z;
}

bool al::reboundVecRestrict(sead::Vector3f* velocity, const sead::Vector3f& normal, f32 rate, f32 limit)
{
    sead::Vector3f rebound;
    sead::Vector3f hitVelocity;
    sead::Vector3f reboundTmp;
    sead::Vector3f normalVelocity;
    sead::Vector3f normalVelocityTmp;
    sead::Vector3f hitVelocityTmp;
    s32 isRebound;
    f32 normalSpeed = normal.x * velocity->x + normal.y * velocity->y + normal.z * velocity->z;
    if (!(normalSpeed < -limit)) {
        if (0.0f > normalSpeed) {
            normalVelocityTmp.setMul(normal, normalSpeed);
            normalVelocity = normalVelocityTmp;
            velocity->setSub(*velocity, normalVelocity);
            return false;
        }
        isRebound = 0;
    } else {
        hitVelocityTmp.setMul(normal, normalSpeed);
        hitVelocity = hitVelocityTmp;
        reboundTmp.setMul(hitVelocity, rate + 1.0f);
        rebound = reboundTmp;
        velocity->setSub(*velocity, rebound);
        isRebound = 1;
    }
    return isRebound;
}

void al::addVelocityLimit(al::LiveActor* actor, const sead::Vector3f& velocity, f32 maxSpeed)
{
    sead::Vector3f newVelocity;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 currentVelocity = vcall<s32>(poseKeeper, 0x8);
    f32 velocityX = field<f32>(currentVelocity, 0x0);
    f32 velocityY = field<f32>(currentVelocity, 0x4);
    newVelocity.z = field<f32>(currentVelocity, 0x8);
    newVelocity.x = velocityX;
    newVelocity.y = velocityY;
    al::addVecLimit(&newVelocity, velocity, maxSpeed);
    al::ActorPoseKeeperBase* velocityPoseKeeper = actor->mPoseKeeper;
    copy<3>((void*)vcall<s32>(velocityPoseKeeper, 0x20), &newVelocity);
}

// The part of a vector along a direction.
f32 al::parallelizeVec(sead::Vector3f* out, const sead::Vector3f& dir, const sead::Vector3f& vec)
{
    f32 dot = dir.x * vec.x + dir.y * vec.y + dir.z * vec.z;
    out->setMul(dir, dot);
    return dot;
}

void al::SphereHitInfo::calcFixVectorNormal(sead::Vector3f* fixVector, sead::Vector3f* fixNormal)
{
    sead::Vector3f* normalX = fixVector;
    normalX->setMul(mTriangle.mNormals[0], mDepth);
    if (fixNormal) {
        normalX = (sead::Vector3f*)bits(mTriangle.mNormals[0].x);
        f32 normalY = mTriangle.mNormals[0].y;
        f32 normalZ = mTriangle.mNormals[0].z;
        fixNormal->x = flt((s32)normalX);
        fixNormal->y = normalY;
        fixNormal->z = normalZ;
    }
}

void al::rotateQuatMoment(sead::Quatf* out, const sead::Quatf& quat, const sead::Vector3f& moment)
{
    sead::Quatf rotation;
    sead::Vector3f axis;
    s32 angleWork[2];
    al::separateScalarAndDirection((f32*)angleWork, &axis, moment);
    makeQuat(&rotation, &axis, field<f32>(angleWork, 0x0));
    multiplyQuat(out, &rotation, (sead::Quatf*)&quat);
    sead::normalizeQuat(out);
}

void al::calcMomentRollBall(sead::Vector3f* out, const sead::Vector3f& velocity, const sead::Vector3f& up, f32 radius)
{
    sead::Vector3f moment;
    sead::Vector3f upDir;
    upDir.x = up.x;
    upDir.y = up.y;
    upDir.z = up.z;
    if (!al::normalizeOrZero(&upDir)) {
        crossProduct(&moment, &upDir, (sead::Vector3f*)&velocity);
        moment.setMul(moment, 1.0f / radius);
        *out = moment;
        return;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}
