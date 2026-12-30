#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class RenderTargetDescription; } }

// 0x20 bytes, as far as is known
class nw::gfx::RenderTargetDescription
{
public:
    s32 mWidth; // 0
    s32 mHeight; // 4
    u16 mColorFormat; // 8
    u16 mDepthFormat; // A
    s32 mColorMemoryArea; // C
    s32 mDepthMemoryArea; // 10
    u8 unk14[0xc];
};
