#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class ResFloatSegment; } }

// A piece of a curve. mFlags: 1 when the value stays the same (it follows), then three bits each for how to go from key to key and for how the keys are stored.
// 0xc bytes, as far as is known
class nw::anim::ResFloatSegment
{
public:
    f32 mStartFrame; // 0
    f32 mEndFrame; // 4
    u32 mFlags; // 8
};
