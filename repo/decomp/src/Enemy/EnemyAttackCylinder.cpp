#include "Enemy/EnemyAttackCylinder.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool al::sendMsgKillerAttack(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x26, sender, receiver);
}

bool al::isHitCylinderSensor(al::HitSensor* self, const sead::Vector3f& pos, const sead::Vector3f& axis, f32 radius)
{
    sead::Vector3f verticalDiff;
    sead::Vector3f vector;
    sead::Vector3f diff;
    diff.setSub(pos, self->mPosition);
    vector = diff;
    al::verticalizeVec(&verticalDiff, axis, vector);
    f32 x9 = verticalDiff.x;
    f32 y = verticalDiff.y;
    f32 z = verticalDiff.z;
    return __builtin_sqrtf(x9 * x9 + y * y + z * z) <= self->mRadius + radius ? 1 : 0;
}

bool rp::sendMsgEnemyAttackCylinder(al::HitSensor* receiver, al::HitSensor* sender, const sead::Vector3f& pos, const sead::Vector3f& axis, f32 radius)
{
    s32 b50[9];
    bool isHit;
    f32 innerRadius = radius - 20.0f;
    if (innerRadius < 0.0f) {
        innerRadius = 0.0f;
    } else if (innerRadius > radius) {
        innerRadius = radius;
    }
    ((sead::Vector3f*)((s32)b50 + 0x18))->setSub(receiver->mPosition, sender->mPosition);
    copy<3>((void*)((s32)b50 + 0xC), (void*)((s32)b50 + 0x18));
    sead::Vector3f* gravity = &al::getGravity(sender->mParentActor);
    f32 upX = -gravity->x;
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    al::verticalizeVec((sead::Vector3f*)((s32)b50 + 0xC), axis, *(sead::Vector3f*)((s32)b50 + 0xC));
    f32 x17 = field<f32>(b50, 0xC);
    f32 x18 = field<f32>(b50, 0x10);
    f32 x19 = field<f32>(b50, 0x14);
    if (!(x17 * x17 + x18 * x18 + x19 * x19 < innerRadius * innerRadius)) {
        al::normalize((sead::Vector3f*)((s32)b50 + 0xC));
        al::tryNormalize((sead::Vector3f*)b50, al::getVelocity(sender->mParentActor));
        f32 upRate = upX * field<f32>(b50, 0x0) + upY * field<f32>(b50, 0x4) + upZ * field<f32>(b50, 0x8);
        if (!(field<f32>(b50, 0x10) < 0.0f)) {
            f32 absUpRate = upRate;
            if (!(absUpRate > 0.0f)) absUpRate = -absUpRate;
            if (!al::isNearZero(absUpRate, 0.001f)) {
                isHit = al::isNearZero(upRate - 1.0f, 0.001f);
                if (!isHit) return isHit;
            }
        }
    }
    ((sead::Vector3f*)((s32)b50 + 0x18))->setSub(pos, receiver->mPosition);
    copy<3>((void*)((s32)b50 + 0xC), (void*)((s32)b50 + 0x18));
    al::verticalizeVec((sead::Vector3f*)b50, axis, *(sead::Vector3f*)((s32)b50 + 0xC));
    f32 x46 = field<f32>(b50, 0x0);
    f32 x47 = field<f32>(b50, 0x4);
    f32 x48 = field<f32>(b50, 0x8);
    if (__builtin_sqrtf(x46 * x46 + x47 * x47 + x48 * x48) <= receiver->mRadius + radius) {
        al::LiveActor* parentActor = receiver->mParentActor;
        return parentActor->receiveMsg(0x2D, sender, receiver);
    }
    isHit = false;
    return isHit;
}
