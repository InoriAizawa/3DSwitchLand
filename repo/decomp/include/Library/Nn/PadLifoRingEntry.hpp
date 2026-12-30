#pragma once

#include "Types.hpp"

namespace nn { namespace hid { class PadLifoRingEntry; } }

// 0x10 bytes, as far as is known
class nn::hid::PadLifoRingEntry
{
public:
    u32 mHold; // 0
    u32 mTrigger; // 4
    u32 mRelease; // 8
    s16 mStickX; // C
    s16 mStickY; // E
};
