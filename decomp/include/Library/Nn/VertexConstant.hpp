#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class VertexConstant; } }

// 0x14 bytes, as far as is known
class nn::gr::VertexConstant
{
public:
    bool mIsEnabled; // 0
    u8 unk1[0x3];
    f32 mValues[4]; // 4
};
