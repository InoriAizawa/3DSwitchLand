#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class DepthTest; } }
namespace nn { namespace gr { class RenderState; } }

// 0x8 bytes, as far as is known
class nn::gr::DepthTest
{
public:
    u32* makeCommand(u32* command, bool updatesAccess); // 00223C9C

    bool mIsEnabled; // 0
    bool mIsWriteEnabled; // 1
    u8 mFunction; // 2
    u8 unk3[0x1];
    nn::gr::RenderState* mRenderState; // 4
};
