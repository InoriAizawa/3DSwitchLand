#pragma once

#include "Types.hpp"

struct S_001D3F5C_C;
namespace al { class BgmPlayParam; }

// 0x4 bytes, as far as is known
struct S_001D3F5C_C
{
    al::BgmPlayParam* unk0; // 0
};

// 0x30 bytes, as far as is known
class al::BgmPlayParam
{
public:
    const char* mLabel; // 0
    f32 mVolume; // 4
    s32 mBeatNum; // 8
    s32 mStartSample; // C
    s32 mOneMeasureSample; // 10
    const char* mLabelHurry; // 14
    f32 mVolumeHurry; // 18
    s32 mBeatNumHurry; // 1C
    s32 mStartSampleHurry; // 20
    s32 mOneMeasureSampleHurry; // 24
    s32 mKeyNumber; // 28
    bool mIsUseHeadPhoneSwap; // 2C
    bool mIsUseWaterSwap; // 2D
    u8 unk2E[0x2];
};
