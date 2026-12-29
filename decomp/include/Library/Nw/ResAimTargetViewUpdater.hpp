#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResAimTargetViewUpdater; } }

// 0x18 bytes, as far as is known
class nw::gfx::ResAimTargetViewUpdater
{
public:
    u32 mTypeInfo; // 0
    u32 mFlags; // 4
    sead::Vector3f mTargetPosition; // 8
    f32 mTwist; // 14
};

namespace nw { namespace math { sead::Matrix34f* MTX34LookAt(sead::Matrix34f* out, sead::Vector3f* cameraPosition, sead::Vector3f* target, f32 twist); } } // 002CC57C
