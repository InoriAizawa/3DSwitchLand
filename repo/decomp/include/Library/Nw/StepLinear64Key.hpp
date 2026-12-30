#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class StepLinear64Key; } }

// 0x8 bytes, as far as is known
class nw::anim::StepLinear64Key
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
};
