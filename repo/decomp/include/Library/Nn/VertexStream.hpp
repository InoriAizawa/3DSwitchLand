#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class VertexStream; } }

// 0x70 bytes, as far as is known
class nn::gr::VertexStream
{
public:
    void reset(); // 0028D184

    u32 mAddress; // 0
    u8 mFormats[12]; // 4
    s32 mSizes[12]; // 10
    s32 mRegisters[12]; // 40
};
