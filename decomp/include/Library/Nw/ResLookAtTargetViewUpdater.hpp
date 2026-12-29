#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResLookAtTargetViewUpdater; } }

// 0x20 bytes, as far as is known
class nw::gfx::ResLookAtTargetViewUpdater
{
public:
    u32 mTypeInfo; // 0
    u32 mFlags; // 4
    sead::Vector3f mTargetPosition; // 8
    sead::Vector3f mUpwardVector; // 14
};
