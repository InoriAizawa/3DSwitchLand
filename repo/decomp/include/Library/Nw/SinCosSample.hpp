#pragma once

#include "Types.hpp"

namespace nw { namespace math { class SinCosSample; } }

// 0x10 bytes, as far as is known
class nw::math::SinCosSample
{
public:
    f32 mSin; // 0
    f32 mCos; // 4
    f32 mSinDelta; // 8
    f32 mCosDelta; // C
};
