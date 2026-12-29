#pragma once

#include "Types.hpp"

// One kind of camera shake: how long, how many waves and how strong.
// 0x10 bytes, as far as is known
class CameraShakeParam
{
public:
    const char* mName; // 0
    s32 mStepNum; // 4
    s32 mWaveNum; // 8
    f32 mStrength; // C
};
