#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BoneRollerCoasterNrvRun.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "MapObj/BoneRollerCoaster.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void BoneRollerCoaster::exeFall()
{
    s32 b48[15];
    f32 y;
    f32 x = mAccel + 2.0f;
    mAccel = x;
    if (x > 4.0f) x = 4.0f;
    s32 v = unk8C;
    s32 v2 = unk90;
    mAccel = x;
    if (v2 != v) al::startHitReactionStart(this);
    if (al::isActionEnd(this)) al::tryStartAction(this, "BoneRollerCoasterParts");
    f32 x14 = mWheelRotateSpeedL * 0.98f;
    f32 x15 = mWheelRotateSpeedR * 0.98f;
    mSpeed *= 0.94f;
    mWheelRotateSpeedL = x14;
    mWheelRotateSpeedR = x15;
    ((sead::Vector3f*)((s32)b48 + 0x24))->setMul(sead::Vector3f::ey, -2.0f);
    copy<3>((void*)((s32)b48 + 0x18), (void*)((s32)b48 + 0x24));
    mFallVelocity.setAdd(mFallVelocity, *(sead::Vector3f*)((s32)b48 + 0x18));
    mFallVelocity.setMul(mFallVelocity, 0.998f);
    ((sead::Vector3f*)b48)->setAdd(al::getTrans(this), mFallVelocity);
    copy<3>((void*)((s32)b48 + 0xC), b48);
    if (!mBlockRailRider->trySetRailOnArrow(al::getTrans(this), *(sead::Vector3f*)((s32)b48 + 0xC))) {
        copy<3>(al::getTransPtr(this), (void*)((s32)b48 + 0xC));
        return;
    }
    copy<3>(b48, (void*)&sead::Vector3f::ez);
    sead::Vector3f* vector3f = al::getTransPtr(this);
    mBlockRailRider->calcPosAndDir(vector3f, (sead::Vector3f*)b48);
    al::calcFrontDir((sead::Vector3f*)((s32)b48 + 0x24), this);
    f32 x42 = field<f32>(b48, 0x0);
    f32 x43 = field<f32>(b48, 0x4);
    f32 x44 = field<f32>(b48, 0x8);
    if (field<f32>(b48, 0x24) * x42 + field<f32>(b48, 0x28) * x43 + field<f32>(b48, 0x2C) * x44 <= 0.0f) {
        field<f32>(b48, 0x0) = -x42;
        field<f32>(b48, 0x4) = -x43;
        field<f32>(b48, 0x8) = -x44;
        mBlockRailRider->reverse();
    }
    mSpeed = mFallVelocity.x * field<f32>(b48, 0x0) + mFallVelocity.y * field<f32>(b48, 0x4) + mFallVelocity.z * field<f32>(b48, 0x8);
    f32 x45 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mFallVelocity.z = sead::Vector3f::zero.z;
    mFallVelocity.x = x45;
    mFallVelocity.y = y;
    al::verticalizeVec((sead::Vector3f*)b48, al::getGravity(this), *(sead::Vector3f*)b48);
    if (!al::normalizeOrZero((sead::Vector3f*)b48)) {
        sead::Vector3f* vector3f2 = &al::getGravity(this);
        f32 x62 = -vector3f2->x;
        f32 x63 = -vector3f2->y;
        field<f32>(b48, 0x38) = -vector3f2->z;
        field<f32>(b48, 0x30) = x62;
        field<f32>(b48, 0x34) = x63;
        al::makeQuatFrontUp(al::getQuatPtr(this), *(sead::Vector3f*)b48, *(sead::Vector3f*)((s32)b48 + 0x30));
    }
    al::setNerve(this, &sBoneRollerCoasterNrvRun);
    if (mIsFirstFall) {
        mIsFirstFall = false;
    } else {
        al::tryStartAction(this, "Fall");
        al::startHitReaction(this, "\222\205\222\156" /* 着地 */);
    }
}
