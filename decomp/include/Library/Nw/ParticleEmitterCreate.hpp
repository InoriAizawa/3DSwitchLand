#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResParticleEmitter; } }

// 0xc4 bytes, as far as is known
class nw::gfx::ResParticleEmitter
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x24];
    s32 mAnimGroupNum; // 28
    u8 unk2C[0x90];
    s32 unkBC; // BC
    u8 unkC0; // C0
    u8 unkC1[0x3];
};
