#pragma once

#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResSkeletalModel; } }

// 0xe4 bytes, as far as is known
class nw::gfx::ResSkeletalModel : public nw::gfx::ResModel
{
public:
    u8 unkD8[0x8];
    s32 mSkeletonOffset; // E0
};
