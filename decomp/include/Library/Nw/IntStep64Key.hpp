#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class IntStep64Key; } }

// 0x8 bytes, as far as is known
class nw::anim::IntStep64Key
{
public:
    f32 mFrame; // 0
    s32 mValue; // 4
};
