#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0022DD6C_;
namespace nngx { class TextureImage; }

// 0x4 bytes, as far as is known
struct S_0022DD6C_
{
    nngx::TextureImage* unk0; // 0
};

// The pixels of a texture or render buffer, with all mipmap levels; mAddress is what the graphics chip reads, mMainMemoryBuffer a copy for the CPU.
// 0x44 bytes, as far as is known
class nngx::TextureImage
{
public:
    u32 mAddress; // 0
    u8* mMainMemoryBuffer; // 4
    void* mSource; // 8
    s32 mWidth; // C
    s32 mHeight; // 10
    s32 mFormat; // 14
    s32 mType; // 18
    s32 mHardwareFormat; // 1C
    s32 mSize; // 20
    s32 mRedBits; // 24
    s32 mGreenBits; // 28
    s32 mBlueBits; // 2C
    s32 mAlphaBits; // 30
    s32 mLevelNum; // 34
    s32 mBitsPerPixel; // 38
    s32 mArea; // 3C
    s32 mId; // 40
};

void glGetRenderbufferParameteriv(s32 target, s32 pname, s32* params); // 0022DD6C
void glGetFramebufferAttachmentParameteriv(s32 target, s32 attachment, s32 name, s32* value); // 0022DEA4
namespace nw { namespace gfx { void getFrameBufferAddresses(s32 frameBuffer, void** colorBuffer, void** depthBuffer); } } // 002B3814
