#include "Player/PlayerWearBoxParts.hpp"

#include "Enemy/HitSensor.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PlayerWearBoxTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003CE988[];

void PlayerWearBox::enableWear()
{
    mIsEnableWear = true;
}

void PlayerWearBox::disableWear()
{
    mIsEnableWear = false;
}

bool PlayerWearBox::wear(const s32& kind, al::HitSensor* boxSensor)
{
    s32 v;
    if ((s32)mWearFlags != 0) {
        v = 0;
    } else {
        mWearFlags = lsl(1, kind);
        mBoxSensors[kind] = boxSensor;
        v = 1;
    }
    return v;
}

PlayerWearBox::PlayerWearBox()
{
    mWearFlags = 0;
    mIsEnableWear = true;
    mPlayerSensor = NULL;
    mBoxSensors = (al::HitSensor**)operator new[](8);
    void* p = operator new(8);
    if (p) {
        field<u8>(p, 0x4) = 0;
        field<u8>(p, 0x5) = 0;
        field<s32>(p, 0x0) = (s32)data_003CE988;
    }
    mRemoveInfo = (PlayerBlockRemoveInfo*)p;
    mIsRemoving = false;
    *mBoxSensors = NULL;
    mBoxSensors[1] = NULL;
}

bool PlayerWearBox::isWearKind(const s32& kind)
{
    s32 v = mWearFlags & lsl(1, kind);
    if (v != 0) v = 1;
    return v;
}

bool PlayerWearBox::isWear()
{
    u32 wearFlags = mWearFlags;
    if ((s32)wearFlags != 0) wearFlags = 1;
    return wearFlags;
}

bool PlayerWearBox::isEnableWear()
{
    return mIsEnableWear;
}
