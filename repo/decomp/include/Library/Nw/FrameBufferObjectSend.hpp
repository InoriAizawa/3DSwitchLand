#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class FrameBufferObject; } }

// 0x20 bytes, as far as is known
class nw::gfx::FrameBufferObject
{
public:
    void setFrameBuffer(s32 frameBuffer); // 002A3B90

    s32 mFrameBuffer; // 0
    s32 mHeight; // 4
    s32 mWidth; // 8
    s32 mColorFormat; // C
    s32 mDepthFormat; // 10
    void* mColorBuffer; // 14
    void* mDepthBuffer; // 18
    bool mIsBlock32; // 1C
    u8 unk1D[0x3];
};

namespace nw { namespace gfx { void sendFrameBufferObject(nw::gfx::FrameBufferObject* frameBufferObject); } } // 0033A670
