#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class Hermite128Key; } }

// 0x10 bytes, as far as is known
class nw::anim::Hermite128Key
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
    f32 mInSlope; // 8
    f32 mOutSlope; // C
};
