#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class UnifiedHermite48Key; } }

// 0x6 bytes, as far as is known
class nw::anim::UnifiedHermite48Key
{
public:
    u16 mFrame; // 0
    u16 mValue; // 2
    s16 mSlope; // 4
};
