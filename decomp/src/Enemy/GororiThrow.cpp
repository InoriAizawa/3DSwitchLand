#include "Enemy/GororiThrow.hpp"

#include "Enemy/Gorori.hpp"
#include "Enemy/GororiParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GororiNrvHold.hpp"
#include "Library/Nerve/GororiNrvMove.hpp"
#include "Library/Nerve/GororiNrvPrepare.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void Gorori::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::setQuat(this, quat);
    al::setNerve(this, &sGororiNrvPrepare);
    al::invalidateClipping(this);
    al::onDrawClipping(this);
    appear();
    if (al::isNerve(this, &sGororiNrvPrepare)) al::setNerve(this, &sGororiNrvMove);
    mIsStartLaunchReaction = false;
    f32 x29 = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    mSpeed = (f32)toInt(__builtin_sqrtf(x29 * x29 + y * y + z * z));
    f32 radius = al::getSensorRadius(this);
    mFilterStep = toInt(radius * 2.0f / mSpeed);
}

void Gorori::startThrow(const sead::Vector3f& velocity)
{
    f32 x = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    mSpeed = (f32)toInt(__builtin_sqrtf(x * x + y * y + z * z));
    f32 x2 = al::getSensorRadius(this);
    mFilterStep = toInt(x2 * 2.0f / mSpeed);
    al::setNerve(this, &sGororiNrvMove);
}

bool Gorori::isEnableThrow()
{
    return al::isDead(this);
}

void Gorori::hold(sead::Matrix34f* holdMtx, sead::Vector3f* holdOffset)
{
    mHoldMtx = holdMtx;
    mHoldOffset = holdOffset;
    al::setVelocityZero(this);
    sead::Matrix34f* holdMtx2 = mHoldMtx;
    sead::Vector3f* trans = al::getTransPtr(this);
    trans->x = holdMtx2->m[0][3];
    trans->y = holdMtx2->m[1][3];
    trans->z = holdMtx2->m[2][3];
    al::invalidateClipping(this);
    al::onDrawClipping(this);
    appear();
    mIsStartLaunchReaction = false;
    al::setNerve(this, &sGororiNrvHold);
}
