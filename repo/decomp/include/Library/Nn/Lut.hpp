#pragma once

#include "Types.hpp"

namespace nngx { class Lut; }

// A lookup table: the values given to glTexImage1D, and what they become for each use of the table; mDirtyFlags tells which of these have to be made again.
// 0x820 bytes, as far as is known
class nngx::Lut
{
public:
    u8 unk0[0x4];
    f32 mValues[512]; // 4
    s32* mLightingData; // 804
    s32* mFogData; // 808
    s32* mGasData; // 80C
    s32* mNoiseData; // 810
    s32* mAlphaMapData; // 814
    u8* mColorData; // 818
    s32 mDirtyFlags; // 81C
};
