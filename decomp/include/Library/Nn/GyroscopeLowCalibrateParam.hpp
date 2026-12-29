#pragma once

#include "Types.hpp"

namespace nn { namespace hid { class GyroscopeLowCalibrateParam; } }

// What the chip measures at rest and while turning both ways at a known speed, for each axis.
// 0x12 bytes, as far as is known
class nn::hid::GyroscopeLowCalibrateParam
{
public:
    s16 mZeroX; // 0
    s16 mPlusX; // 2
    s16 mMinusX; // 4
    s16 mZeroY; // 6
    s16 mPlusY; // 8
    s16 mMinusY; // A
    s16 mZeroZ; // C
    s16 mPlusZ; // E
    s16 mMinusZ; // 10
};
