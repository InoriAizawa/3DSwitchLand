#pragma once

#include "Types.hpp"

// 0x10 bytes, as far as is known
class PaneMovementSpeedHistory
{
public:
    f32* mSpeeds; // 0
    s32 mMaxNum; // 4
    s32 mHead; // 8
    s32 mNum; // C
};
