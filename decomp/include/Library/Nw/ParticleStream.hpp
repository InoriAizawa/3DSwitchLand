#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ParticleStream; } }

// 0xc bytes, as far as is known
class nw::gfx::ParticleStream
{
public:
    s32 mUsage; // 0
    bool mIsPerParticle; // 4
    u8 unk5[0x3];
    void* mBuffer; // 8
};
