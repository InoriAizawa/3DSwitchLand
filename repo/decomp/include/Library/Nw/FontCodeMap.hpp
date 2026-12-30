#pragma once

#include "Types.hpp"

namespace nw { namespace font { class FontCodeMap; } }

// Turns codes into numbers of letters. mMappingMethod 0: one after the other, 1: with a table, 2: a sorted list of pairs to search.
// 0x10 bytes, as far as is known
class nw::font::FontCodeMap
{
public:
    u16 mCodeBegin; // 0
    u16 mCodeEnd; // 2
    u16 mMappingMethod; // 4
    u8 unk6[0x2];
    nw::font::FontCodeMap* mNext; // 8
    u16 mMapInfo[1]; // C
    u8 unkE[0x2];
};
