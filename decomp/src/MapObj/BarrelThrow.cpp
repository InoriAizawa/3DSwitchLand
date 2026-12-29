#include "MapObj/BarrelThrow.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Barrel.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void Barrel::startThrow(const sead::Vector3f& velocity)
{
    sead::Vector3f frontDir2;
    sead::Vector3f throwVelocity2;
    sead::Vector3f throwVelocity;
    f32 x = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    mSpeed = __builtin_sqrtf(x * x + y * y + z * z);
    al::tryStartAction(this, "Wait");
    frontDir2 = *&sead::Vector3f::zero;
    al::calcFrontDirByQuat(&frontDir2, this);
    al::onCollide(this);
    throwVelocity.setMul(frontDir2, mSpeed);
    throwVelocity2 = throwVelocity;
    al::setVelocity(this, throwVelocity2);
    al::startHitReaction(this, "\224\255\216\313" /* 発射 */);
    al::startNerveAction(this, "FallFirst");
}

bool Barrel::isEnableThrow()
{
    return al::isDead(this);
}

void Barrel::hold(sead::Matrix34f* holdMtx, sead::Vector3f* holdOffset)
{
    mThrownStep = 0;
    mHoldMtx = holdMtx;
    mHoldOffset = holdOffset;
    al::setVelocityZero(this);
    al::updatePoseQuat(this, sead::Quatf::unit);
    sead::Matrix34f* holdMtx2 = mHoldMtx;
    sead::Vector3f* trans = al::getTransPtr(this);
    trans->x = holdMtx2->m[0][3];
    trans->y = holdMtx2->m[1][3];
    trans->z = holdMtx2->m[2][3];
    al::startNerveAction(this, "Wait");
    al::invalidateClipping(this);
    al::onDrawClipping(this);
    appear();
}
