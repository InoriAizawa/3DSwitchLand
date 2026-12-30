#pragma once

#include "Types.hpp"

namespace nngx { class Light; }

// 0x70 bytes, as far as is known
class nngx::Light
{
public:
    bool mIsEnabled; // 0
    u8 unk1[0x3];
    f32 mAmbient[4]; // 4
    f32 mDiffuse[4]; // 14
    f32 mSpecular0[4]; // 24
    f32 mSpecular1[4]; // 34
    f32 mPosition[4]; // 44
    f32 mSpotDirection[3]; // 54
    s32 mSpotLut; // 60
    f32 mDistanceAttenuationBias; // 64
    f32 mDistanceAttenuationScale; // 68
    s32 mDistanceAttenuationLut; // 6C
};
