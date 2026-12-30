#pragma once

#include "Library/Nw/CalculatedTransform.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultTransform; } }

// 0x48 bytes, as far as is known
class nw::gfx::AnimResultTransform
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    nw::gfx::CalculatedTransform mTransform; // 8
};
