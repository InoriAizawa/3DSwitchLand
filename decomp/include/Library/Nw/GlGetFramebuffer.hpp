#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_00377DA4;
namespace nngx { class FrameBufferState; }
namespace nngx { class TextureImage; }

// 0x10 bytes, as far as is known
struct S_00377DA4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

namespace nngx { void getFramebufferIntegerv(u32 name, s32* params); } // 00377DA4
namespace nngx { nngx::TextureImage* getColorBuffer(); } // 00377EA8
namespace nngx { nngx::TextureImage* getDepthBuffer(); } // 00377EC0

extern nngx::FrameBufferState* sFrameBufferState;
