#pragma once

#include "Types.hpp"

// 0x28 bytes, as far as is known
class HammerBrosHammerParam
{
public:
    f32* mAirResistance; // 0
    f32* mGravity; // 4
    f32* mGravityMiddle; // 8
    f32* mGravityNear; // C
    f32* mSpeedNear; // 10
    f32* mMaxHeight; // 14
    f32* mMaxHeightMiddle; // 18
    f32* mNearDistance; // 1C
    f32* mMiddleDistance; // 20
    s32* mSensorInvalidStep; // 24
};
