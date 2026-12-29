#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultVector3; } }

// 0x14 bytes, as far as is known
class nw::gfx::AnimResultVector3
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    sead::Vector3f mValue; // 8
};
