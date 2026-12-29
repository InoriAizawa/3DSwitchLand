#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BalanceTruckNrvOnGround.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "MapObj/BalanceTruck.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BalanceTruck::exeFall()
{
    s32 b60[19];
    if (al::isInDeathArea(al::getTrans(this))) {
        al::startHitReactionBreak(this);
        kill();
    }
    updateTilt();
    f32 x17 = mWheelSpeedL * 0.98f;
    f32 wheelSpeedR = mWheelSpeedR * 0.98f;
    mSpeed *= 0.94f;
    mWheelSpeedL = x17;
    mWheelSpeedR = wheelSpeedR;
    ((sead::Vector3f*)((s32)b60 + 4))->setMul(sead::Vector3f::ey, -2.0f);
    copy<3>((void*)((s32)b60 + 0x24), (void*)((s32)b60 + 4));
    mFallVelocity.setAdd(mFallVelocity, *(sead::Vector3f*)((s32)b60 + 0x24));
    mFallVelocity.setMul(mFallVelocity, 0.995f);
    f32 fallX = mFallVelocity.x;
    f32 y = mFallVelocity.y;
    f32 fallZ = mFallVelocity.z;
    s32 fallSpeed = toInt(__builtin_sqrtf(fallX * fallX + y * y + fallZ * fallZ));
    if (fallSpeed > 0x3C) mFallVelocity.setMul(mFallVelocity, 60.0f / (f32)fallSpeed);
    ((sead::Vector3f*)b60)->setAdd(al::getTrans(this), mFallVelocity);
    copy<3>((void*)((s32)b60 + 0x18), b60);
    if (!mBlockRailRider->trySetRailOnArrow(al::getTrans(this), *(sead::Vector3f*)((s32)b60 + 0x18))) {
        copy<3>(al::getTransPtr(this), (void*)((s32)b60 + 0x18));
        return;
    }
    f32 landVelocityY = mFallVelocity.y;
    f32 absLandVelocityY = landVelocityY;
    if (!(landVelocityY > 0.0f)) absLandVelocityY = -absLandVelocityY;
    f32 landVolume = absLandVelocityY * 0.033333335f;
    if (landVolume < 0.1f) {
        landVolume = 0.1f;
    } else if (landVolume > 1.25f) {
        landVolume = 1.25f;
    }
    al::startSeByNameWithVolume(&((al::IUseAudioKeeper&)*this), "SeOjBalanceTruckGround", landVolume);
    copy<3>((void*)((s32)b60 + 0xC), (void*)&sead::Vector3f::ez);
    sead::Vector3f* transPtr = al::getTransPtr(this);
    mBlockRailRider->calcPosAndDir(transPtr, (sead::Vector3f*)((s32)b60 + 0xC));
    al::calcFrontDir((sead::Vector3f*)b60, this);
    f32 railDirX = field<f32>(b60, 0xC);
    f32 railDirY = field<f32>(b60, 0x10);
    f32 railDirZ = field<f32>(b60, 0x14);
    if (field<f32>(b60, 0x0) * railDirX + field<f32>(b60, 0x4) * railDirY + field<f32>(b60, 0x8) * railDirZ <= 0.0f) {
        field<f32>(b60, 0xC) = -railDirX;
        field<f32>(b60, 0x10) = -railDirY;
        field<f32>(b60, 0x14) = -railDirZ;
        mBlockRailRider->reverse();
    }
    mSpeed = mFallVelocity.x * field<f32>(b60, 0xC) + mFallVelocity.y * field<f32>(b60, 0x10) + mFallVelocity.z * field<f32>(b60, 0x14);
    f32 x58 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    mFallVelocity.z = sead::Vector3f::zero.z;
    mFallVelocity.x = x58;
    mFallVelocity.y = y3;
    al::verticalizeVec((sead::Vector3f*)((s32)b60 + 0xC), al::getGravity(this), *(sead::Vector3f*)((s32)b60 + 0xC));
    if (!al::normalizeOrZero((sead::Vector3f*)((s32)b60 + 0xC))) {
        sead::Vector3f* gravity = &al::getGravity(this);
        f32 upX = -gravity->x;
        f32 upY = -gravity->y;
        field<f32>(b60, 0x48) = -gravity->z;
        field<f32>(b60, 0x40) = upX;
        field<f32>(b60, 0x44) = upY;
        al::makeQuatFrontUp(al::getQuatPtr(this), *(sead::Vector3f*)((s32)b60 + 0xC), *(sead::Vector3f*)((s32)b60 + 64));
    }
    al::setNerve(this, &sBalanceTruckNrvOnGround);
    if (-landVelocityY < 60.0f) {
        al::startHitReaction(this, "\222\205\222\156" /* 着地 */);
        return;
    }
    al::startHitReaction(this, "\222\205\222\156[\213\255]" /* 着地[強] */);
}
