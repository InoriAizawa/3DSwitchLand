#pragma once

#include "Types.hpp"

namespace nngx { class DisplayBuffer; }

// 0x1c bytes, as far as is known
class nngx::DisplayBuffer
{
public:
    s32 mId; // 0
    u32 mAddress; // 4
    s32 mFormat; // 8
    s32 mWidth; // C
    s32 mHeight; // 10
    s32 mArea; // 14
    nngx::DisplayBuffer* mNext; // 18
};
