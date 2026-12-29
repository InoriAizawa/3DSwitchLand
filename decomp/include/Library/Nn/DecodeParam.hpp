#pragma once

#include "Types.hpp"

namespace nn { namespace jpeg { class DecodeParam; } }

// What the caller may set before it decodes a picture. Bit 1 of mFlags: the picture must have exactly the size that is given; bit 0: the standard Huffman tables may be missing.
// 0x8 bytes, as far as is known
class nn::jpeg::DecodeParam
{
public:
    s32 mStride; // 0
    u32 mFlags; // 4
};
