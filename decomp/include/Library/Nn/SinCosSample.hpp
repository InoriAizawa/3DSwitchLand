#pragma once

#include "Types.hpp"

namespace nn { namespace math { class SinCosSample; } }

// The sine and cosine at one of 256 angles, and how far it is to those at the next.
// 0x10 bytes, as far as is known
class nn::math::SinCosSample
{
public:
    f32 mSin; // 0
    f32 mSinDelta; // 4
    f32 mCos; // 8
    f32 mCosDelta; // C
};
