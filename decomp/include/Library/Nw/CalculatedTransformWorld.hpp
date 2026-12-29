#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0033A904;
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class WorldMatrixUpdater; } }

// 0xc bytes, as far as is known
struct S_0033A904
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace nw { namespace gfx { void calcWorldTransformSoftimage(nw::gfx::WorldMatrixUpdater* updater, nw::gfx::CalculatedTransform* world, sead::Vector3f* worldScale, nw::gfx::CalculatedTransform* local, nw::gfx::CalculatedTransform* parentWorld); } } // 0033A904
namespace nw { namespace gfx { void calcWorldTransformMaya(nw::gfx::WorldMatrixUpdater* updater, nw::gfx::CalculatedTransform* world, sead::Vector3f* worldScale, nw::gfx::CalculatedTransform* local, nw::gfx::CalculatedTransform* parentWorld, nw::gfx::CalculatedTransform* parentLocal); } } // 0033AA8C
