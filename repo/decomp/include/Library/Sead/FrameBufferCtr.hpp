#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/LogicalFrameBuffer.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class RenderBuffer; } }
namespace sead { class FrameBufferCtr; }

// 0x48 bytes, as far as is known
class nn::gr::RenderBuffer
{
public:
    RenderBuffer(); // 0028F008
    u32* makeBindCommand(u32* command, u32 flags, bool addsFlush); // 0033778C
    void clear(u32 flags, bool splitsCommandList); // 001EE594

    u32 mColorAddress; // 0
    u8 mColorFormat; // 4
    bool mIsBlock32; // 5
    u8 unk6[0x2];
    s32 mColorWidth; // 8
    s32 mColorHeight; // C
    sead::Color4f mClearColor; // 10
    nn::gr::RenderBuffer* unk20; // 20
    u32 mDepthAddress; // 24
    u8 mDepthFormat; // 28
    u8 unk29[0x3];
    s32 mDepthWidth; // 2C
    s32 mDepthHeight; // 30
    f32 mClearDepth; // 34
    u8 mClearStencil; // 38
    u8 unk39[0x3];
    nn::gr::RenderBuffer* unk3C; // 3C
    s32 mWidth; // 40
    s32 mHeight; // 44
};

// 0x64 bytes
class sead::FrameBufferCtr : public sead::LogicalFrameBuffer
{
public:
    FrameBufferCtr(nn::gr::RenderBuffer* renderBuffer, sead::Vector2f* virtualSize, void* a3, f32 x, f32 y, f32 width, f32 height); // 0028F134
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void bindImpl_(); // 0036E2F8 v08

    sead::Vector2f mVirtualSize; // 4
    f32 mMinX; // C
    f32 mMinY; // 10
    f32 mMaxX; // 14
    f32 mMaxY; // 18
    nn::gr::RenderBuffer mRenderBuffer; // 1C
};
