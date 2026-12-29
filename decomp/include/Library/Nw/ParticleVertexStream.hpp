#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ParticleVertexStream; } }

// A vertex attribute of the particles: a value for each particle in two buffers that take turns, or one value for all.
// 0x1c bytes, as far as is known
class nw::gfx::ParticleVertexStream
{
public:
    s32 mUsage; // 0
    s32 mFormat; // 4
    u8 mDimension; // 8
    bool mIsPerParticle; // 9
    u8 unkA[0x2];
    void* mBuffers[2]; // C
    void* mCommands[2]; // 14
};
