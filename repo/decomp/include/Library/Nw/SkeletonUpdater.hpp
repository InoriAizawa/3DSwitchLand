#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class Skeleton; } }
namespace nw { namespace gfx { class SkeletonUpdater; } }
namespace nw { namespace gfx { class WorldMatrixUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// Works out the world transforms of a skeleton's joints from their local ones, the way the skeleton's scaling rule wants it.
// 0x8 bytes, as far as is known
class nw::gfx::SkeletonUpdater
{
public:
    virtual ~SkeletonUpdater(); // 002A27F8 v00
    static nw::gfx::SkeletonUpdater* create(s32 unused, nw::os::IAllocator* allocator); // 002A27C0
    void updateSkeleton(nw::gfx::Skeleton* skeleton, nw::gfx::WorldMatrixUpdater* worldMatrixUpdater); // 00338D78

    nw::os::IAllocator* mAllocator; // 4
};
