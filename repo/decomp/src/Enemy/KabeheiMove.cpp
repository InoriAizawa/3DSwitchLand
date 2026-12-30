#include "Enemy/KabeheiMove.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Kabehei.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

bool al::isFaceToTargetDegreeHV(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 degreeH, f32 degreeV)
{
    sead::Vector3f vector;
    sead::Vector3f toTarget;
    sead::Vector3f* vector3f = &al::getGravity(actor);
    vector.setSub(target, al::getTrans(actor));
    toTarget = vector;
    return al::isInAngleDegreeHV(toTarget, front, *vector3f, degreeH, degreeV);
}

bool al::isFaceToTargetDegree(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 degree)
{
    sead::Vector3f vector;
    sead::Vector3f toTarget;
    vector.setSub(target, al::getTrans(actor));
    toTarget = vector;
    return al::isNearAngleDegree(toTarget, front, degree);
}

bool al::isHalfProbability()
{
    s32 v;
    if (sGlobalRandom->getF32() < 0.5f) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool rp::isPlayerJumpTrigger()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(playerActor, 0x98);
    return vcall<bool>(v, 0x8);
}

// True while the player is in front, up to 1000 away.
bool Kabehei::updateEyeTrans()
{
    sead::Vector3f playerOffset;
    s32 isFront;
    f32 z;
    if (rp::isPlayerStatueOnGround()) {
        isFront = 0;
    } else {
        s32 v3 = 0;
        f32 x5 = sead::Vector3f::zero.x;
        f32 y = sead::Vector3f::zero.y;
        playerOffset.z = sead::Vector3f::zero.z;
        playerOffset.x = x5;
        playerOffset.y = y;
        al::calcTransLocalOffset(&playerOffset, this, rp::getPlayerTrans());
        f32 targetZ = 0.0f;
        z = playerOffset.z;
        f32 targetY = targetZ;
        if (z >= -80.0f && z <= 1000.0f) {
            v3 = 1;
            f32 x12 = z * 0.5f;
            playerOffset.z = x12;
            f32 x13 = playerOffset.y - 150.0f;
            playerOffset.y = x13;
            f32 x14 = playerOffset.x;
            targetZ = x14 / __builtin_sqrtf(x14 * x14 + x12 * x12) * -20.0f;
            targetY = x13 / __builtin_sqrtf(x13 * x13 + x12 * x12) * 25.0f;
        }
        isFront = v3;
        f32 x15 = targetY * 0.4f + mEyeTrans.y * 0.6f;
        mEyeTrans.z = targetZ * 0.4f + mEyeTrans.z * 0.6f;
        mEyeTrans.y = x15;
    }
    return isFront;
}

// Moves sideways to stay in front of the player; the result is the direction, 0 if it stands still.
s32 Kabehei::moveToPlayer(f32 accel, f32 friction)
{
    sead::Vector3f toPlayer;
    f32 moveSpeed;
    bool v = rp::isPlayerStatueOnGround();
    if (!v) {
        f32 prevOffset = mMoveOffset;
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        toPlayer.setSub(*vector3f, al::getTrans(this));
        f32 sideDistance = mSideDir.x * toPlayer.x + mSideDir.y * toPlayer.y + mSideDir.z * toPlayer.z;
        f32 sideOffset = sideDistance;
        if (!(sideDistance > 0.0f)) sideDistance = -sideDistance;
        f32 rate = al::normalize(sideDistance, 25.0f, 50.0f);
        if (sideOffset >= 0.0f) mMoveSpeed = flt(toInt((f32)bits(mMoveSpeed) + accel * rate));
        if (!(sideOffset <= -0.0f)) {
            moveSpeed = mMoveSpeed;
        } else {
            moveSpeed = flt(toInt((f32)bits(mMoveSpeed) - accel * rate));
            mMoveSpeed = moveSpeed;
        }
        f32 curOffset = mMoveOffset;
        f32 moveRange = mMoveRange;
        f32 x14 = flt(toInt((f32)bits(moveSpeed) * friction));
        mMoveSpeed = x14;
        f32 newOffset = curOffset + (f32)bits(x14);
        mMoveOffset = newOffset;
        if (newOffset < -moveRange) {
            newOffset = -moveRange;
        } else if (newOffset > moveRange) {
            newOffset = moveRange;
        }
        mMoveOffset = newOffset;
        bool isStopped = al::isNearZero(newOffset - prevOffset, 0.5f);
        if (!isStopped) return sideOffset > 0.0f ? -1 : 1;
    }
    return 0;
}

void rp::removeCoinBox(al::HitSensor* playerSensor, bool isAtGoal, bool isBlowLow)
{
    s32 b18;
    s32 v = field<s32>(playerSensor->mParentActor, 0xA4);
    vcall<void>(v, 0x20);
    b18 = 1;
    ((PlayerWearBox*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xAC))->remove(b18, isAtGoal, isBlowLow);
}
