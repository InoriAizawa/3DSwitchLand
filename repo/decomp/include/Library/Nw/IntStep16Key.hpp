#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class IntStep16Key; } }

// 0x2 bytes, as far as is known
class nw::anim::IntStep16Key
{
public:
    u8 mFrame; // 0
    s8 mValue; // 1
};
