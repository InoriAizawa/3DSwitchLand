#pragma once

#include "Types.hpp"

namespace nn { namespace jpeg { class BitWriter; } }

// Where the encoder's bit stream stands: it lies in the encoder at 34C.
// 0x10 bytes, as far as is known
class nn::jpeg::BitWriter
{
public:
    s32 mBitCount; // 0
    u32 mBits; // 4
    u8* mPosition; // 8
    u8* mOutputLast; // C
};
