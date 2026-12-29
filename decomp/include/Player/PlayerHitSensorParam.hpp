#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x10 bytes, as far as is known
class PlayerHitSensorParam
{
public:
    sead::Vector3f mOffset; // 0
    f32 mRadius; // C
};
