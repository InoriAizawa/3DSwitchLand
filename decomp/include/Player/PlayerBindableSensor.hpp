#pragma once

#include "Types.hpp"

namespace al { class HitSensor; }

// 0x8 bytes, as far as is known
class PlayerBindableSensor
{
public:
    al::HitSensor* mSensor; // 0
    f32 mDepth; // 4
};
