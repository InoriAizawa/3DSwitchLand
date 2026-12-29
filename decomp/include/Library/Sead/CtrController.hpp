#pragma once

#include "Library/Nn/PadStickClampMode.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nn { namespace hid { class Pad; } }
namespace nn { namespace hid { class PadReader; } }
namespace nn { namespace hid { class PadStatus; } }
namespace sead { class ControlDevice; }
namespace sead { class CtrDevice; }

// 0x38 bytes, as far as is known
class nn::hid::PadReader
{
public:
    PadReader(nn::hid::Pad* pad); // 001F572C
    bool ReadLatest(nn::hid::PadStatus* status); // 001F52E8
    void NormalizeStickWithScale(f32* outX, f32* outY, s32 x, s32 y); // 001F54C0

    nn::hid::Pad* mPad; // 0
    s32 mIndex; // 4
    s32 mLatestHold; // 8
    s16 mMinOfStickClampCircle; // C
    s16 mMinOfStickClampCross; // E
    s16 mMinOfStickClampMinimum; // 10
    s16 mMaxOfStickClampCircle; // 12
    s16 mMaxOfStickClampCross; // 14
    s16 mMaxOfStickClampMinimum; // 16
    bool mIsFirstRead; // 18
    PadStickClampMode mStickClampMode; // 19
    s16 mThreshold; // 1A
    f32 mScale; // 1C
    f32 mStickRange; // 20
    f32 mStickRangeChange; // 24
    f32 mPreviousStickLength; // 28
    f32 mPreviousStickLengthChange; // 2C
    s32 mTick[2]; // 30
};

// 0x10 bytes, as far as is known
class sead::ControlDevice
{
public:
    SEAD_RTTI_BASE(sead::ControlDevice);
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

    sead::ListNode mListNode; // 4
    u8 mId; // C
    u8 unkD[0x3];
};

namespace sead { sead::CtrDevice* castToCtrDevice(sead::ControlDevice* device); } // 0039A6DC
