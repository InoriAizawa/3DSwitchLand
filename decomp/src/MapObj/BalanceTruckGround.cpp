#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/BalanceTruckNrvFall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "MapObj/BalanceTruck.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BalanceTruck::exeOnGround()
{
    s32 b90[29];
    field<f32>(b90, 0xC) = 200.0f;
    field<f32>(b90, 0x10) = 0.0f;
    field<f32>(b90, 0x14) = 0.0f;
    al::multVecPose((sead::Vector3f*)((s32)b90 + 0x34), this, *(sead::Vector3f*)((s32)b90 + 0xC));
    field<f32>(b90, 0xC) = -200.0f;
    field<f32>(b90, 0x10) = 0.0f;
    field<f32>(b90, 0x14) = 0.0f;
    al::multVecPose((sead::Vector3f*)((s32)b90 + 64), this, *(sead::Vector3f*)((s32)b90 + 0xC));
    updateTilt();
    mSpeed = (mSpeed + mTilt * 0.25f * 1.15f) * 0.94f;
    sead::Vector3f* trans = &al::getTrans(this);
    s32 lastTransX = bits(trans->x);
    s32 y = bits(trans->y);
    field<s32>(b90, 0x30) = bits(trans->z);
    field<s32>(b90, 0x28) = lastTransX;
    field<s32>(b90, 0x2C) = y;
    copy<3>(b90, (void*)&sead::Vector3f::ez);
    sead::Vector3f* transPtr = al::getTransPtr(this);
    mBlockRailRider->move(transPtr, (sead::Vector3f*)b90, mSpeed);
    sead::Vector3f* gravity = &al::getGravity(this);
    mSpeed = mSpeed + (field<f32>(b90, 0x0) * gravity->x + field<f32>(b90, 0x4) * gravity->y + field<f32>(b90, 0x8) * gravity->z) * 6.0f;
    copy<3>((void*)((s32)b90 + 0x18), (void*)&sead::Vector3f::ez);
    al::verticalizeVec((sead::Vector3f*)((s32)b90 + 0x18), al::getGravity(this), *(sead::Vector3f*)b90);
    if (!al::normalizeOrZero((sead::Vector3f*)((s32)b90 + 0x18))) {
        sead::Vector3f* gravity2 = &al::getGravity(this);
        f32 upY = -gravity2->y;
        f32 upZ = -gravity2->z;
        field<f32>(b90, 0x64) = -gravity2->x;
        field<f32>(b90, 0x68) = upY;
        field<f32>(b90, 0x6C) = upZ;
        al::makeQuatFrontUp(al::getQuatPtr(this), *(sead::Vector3f*)((s32)b90 + 0x18), *(sead::Vector3f*)((s32)b90 + 0x64));
    }
    field<f32>(b90, 0xC) = 200.0f;
    field<f32>(b90, 0x10) = 0.0f;
    field<f32>(b90, 0x14) = 0.0f;
    al::multVecPose((sead::Vector3f*)((s32)b90 + 0x4C), this, *(sead::Vector3f*)((s32)b90 + 0xC));
    field<f32>(b90, 0xC) = -200.0f;
    field<f32>(b90, 0x10) = 0.0f;
    field<f32>(b90, 0x14) = 0.0f;
    al::multVecPose((sead::Vector3f*)((s32)b90 + 0x58), this, *(sead::Vector3f*)((s32)b90 + 0xC));
    ((sead::Vector3f*)((s32)b90 + 0x64))->setSub(*(sead::Vector3f*)((s32)b90 + 0x4C), *(sead::Vector3f*)((s32)b90 + 0x34));
    mWheelSpeedL = (field<f32>(b90, 0x0) * field<f32>(b90, 0x64) + field<f32>(b90, 0x4) * field<f32>(b90, 0x68) + field<f32>(b90, 0x8) * field<f32>(b90, 0x6C)) * 0.01f * 57.295776f;
    ((sead::Vector3f*)((s32)b90 + 0x64))->setSub(*(sead::Vector3f*)((s32)b90 + 0x58), *(sead::Vector3f*)((s32)b90 + 64));
    mWheelSpeedR = (field<f32>(b90, 0x0) * field<f32>(b90, 0x64) + field<f32>(b90, 0x4) * field<f32>(b90, 0x68) + field<f32>(b90, 0x8) * field<f32>(b90, 0x6C)) * 0.01f * 57.295776f;
    mFallVelocity.setSub(al::getTrans(this), *(sead::Vector3f*)((s32)b90 + 0x28));
    if (!mBlockRailRider->isOnRail()) {
        al::invalidateClipping(this);
        al::setNerve(this, &sBalanceTruckNrvFall);
        return;
    }
    if (mBlockRailRider->mIsReachedTerminater) {
        f32 speed = mSpeed;
        f32 absSpeed = speed;
        if (!(speed > 0.0f)) absSpeed = -absSpeed;
        if (absSpeed < 3.0f) {
            mSpeed = 0.0f;
        } else {
            mSpeed = speed * -0.6f;
            al::startHitReaction(this, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
            f32 speed2 = mSpeed;
            if (!(speed2 > 0.0f)) speed2 = -speed2;
            al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*this), "SeOjBalanceTruckHitWall", speed2 * 0.09090909f);
        }
    }
    if (!al::isNearZero(mSpeed, 0.001f)) {
        al::invalidateClipping(this);
        return;
    }
    al::validateClipping(this);
}
