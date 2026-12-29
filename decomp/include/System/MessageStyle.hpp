#pragma once

#include "Types.hpp"

namespace al { class MessageStyle; }

// 0x10 bytes, as far as is known
class al::MessageStyle
{
public:
    s32 mRegionWidth; // 0
    s32 mLineNum; // 4
    s32 mFontIndex; // 8
    s32 mBaseColorIndex; // C
};
