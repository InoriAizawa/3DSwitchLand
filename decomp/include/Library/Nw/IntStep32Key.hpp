#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class IntStep32Key; } }

// 0x4 bytes, as far as is known
class nw::anim::IntStep32Key
{
public:
    u16 mFrame; // 0
    s16 mValue; // 2
};
