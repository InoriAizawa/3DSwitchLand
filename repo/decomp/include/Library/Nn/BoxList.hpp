#pragma once

#include "Library/Nn/BoxName.hpp"
#include "Types.hpp"

namespace nn { namespace cec { class BoxList; } }

// The names of all StreetPass boxes on the console, 24 at most.
// 0x18c bytes, as far as is known
class nn::cec::BoxList
{
public:
    u16 mMagic; // 0
    u8 unk2[0x6];
    s32 mBoxNum; // 8
    nn::cec::BoxName mBoxNames[24]; // C
};
