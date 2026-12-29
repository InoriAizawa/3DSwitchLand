#pragma once

#include "Types.hpp"

namespace nn { namespace ubl { class GlobalList; } }

// The head of the block list that comes from Nintendo. Its two groups of entries follow in the file and are read into buffers of their own.
// 0x80 bytes, as far as is known
class nn::ubl::GlobalList
{
public:
    u32 mMagic; // 0
    u32 mFirstNum; // 4
    u32 mSecondNum; // 8
    u8 mRest[116]; // C
};
