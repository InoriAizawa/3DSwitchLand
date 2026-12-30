#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_003922B0;
struct S_003923F4;
struct S_003923F4_;
namespace nngx { class Buffer; }
namespace nngx { class Texture2D; }

// 0x10 bytes, as far as is known
struct S_003922B0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_003923F4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003923F4_
{
    s32 unk0; // 0
};

s32 sqrtBits(s32 value); // 00391068
namespace nngx { s32 updateTextureUnit2D(nngx::Texture2D* texture, s32 unit); } // 003910B8
namespace nngx { bool allocBufferStorage(nngx::Buffer* buffer); } // 00392114
void glVertexAttrib4fv(s32 index, f32* values); // 003922B0
namespace nn { namespace snd { void copyThreadParameter(void** parameter, void** copy); } } // 003923F4
