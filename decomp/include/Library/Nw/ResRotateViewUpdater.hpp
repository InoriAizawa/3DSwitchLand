#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResRotateViewUpdater; } }

// 0x14 bytes, as far as is known
class nw::gfx::ResRotateViewUpdater
{
public:
    u32 mTypeInfo; // 0
    u32 mFlags; // 4
    sead::Vector3f mViewRotate; // 8
};
