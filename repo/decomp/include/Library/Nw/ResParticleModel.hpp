#pragma once

#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResParticleModel; } }

// 0xe8 bytes, as far as is known
class nw::gfx::ResParticleModel : public nw::gfx::ResModel
{
public:
    u8 unkD8[0x8];
    s32 mParticleSetNum; // E0
    s32 mParticleSetsOffset; // E4
};
