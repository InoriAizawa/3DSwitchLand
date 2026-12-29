#pragma once

#include "Types.hpp"

namespace nn { namespace jpeg { class HuffmanCodes; } }

// The code of every value for encoding, with how many bits it has.
// 0x50c bytes, as far as is known
class nn::jpeg::HuffmanCodes
{
public:
    u8 mSizes[257]; // 0
    u8 unk101[0x3];
    u32 mCodes[257]; // 104
    u8 unk508[0x4];
};
