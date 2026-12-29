#pragma once

#include "Types.hpp"

struct S_C_003D80DC_68;
namespace nw { namespace gfx { class AnimResult; } }
namespace nw { namespace gfx { class AnimSharedCache; } }

// 0x4 bytes, as far as is known
struct S_C_003D80DC_68
{
    nw::gfx::AnimResult* unk0; // 0
};

// For results that several evaluators keep in one place: at which frame they were worked out last.
// 0x1c bytes, as far as is known
class nw::gfx::AnimSharedCache
{
public:
    u8 unk0[0x10];
    f32 mFrame; // 10
    f32 mStepFrame; // 14
    bool mIsDirty; // 18
    u8 unk19[0x3];
};
