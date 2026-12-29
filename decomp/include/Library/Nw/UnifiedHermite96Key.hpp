#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class UnifiedHermite96Key; } }

// 0xc bytes, as far as is known
class nw::anim::UnifiedHermite96Key
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
    f32 mSlope; // 8
};
