#pragma once

#include "Library/Nw/CharWidths.hpp"
#include "Types.hpp"

namespace nw { namespace font { class FontWidth; } }

// 0xc bytes, as far as is known
class nw::font::FontWidth
{
public:
    u16 mIndexBegin; // 0
    u16 mIndexEnd; // 2
    nw::font::FontWidth* mNext; // 4
    nw::font::CharWidths mTable[1]; // 8
    u8 unkB[0x1];
};
