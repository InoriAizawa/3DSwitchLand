#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class WorldMatrixUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// 0x8 bytes, as far as is known
class nw::gfx::WorldMatrixUpdater
{
public:
    virtual ~WorldMatrixUpdater(); // 002A50A4 v00
    static nw::gfx::WorldMatrixUpdater* create(s32 unused, nw::os::IAllocator* allocator); // 002A506C

    nw::os::IAllocator* mAllocator; // 4
};
