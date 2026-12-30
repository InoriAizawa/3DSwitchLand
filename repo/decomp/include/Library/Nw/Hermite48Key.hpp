#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class Hermite48Key; } }

// 0x6 bytes, as far as is known
class nw::anim::Hermite48Key
{
public:
    u8 mFrame; // 0
    u8 mValueLow; // 1
    u8 mValueHigh; // 2
    u8 mInSlopeLow; // 3
    u8 mSlopeMiddle; // 4
    s8 mOutSlopeHigh; // 5
};
