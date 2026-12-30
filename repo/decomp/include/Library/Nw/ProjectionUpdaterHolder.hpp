#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ProjectionUpdater; } }
namespace nw { namespace gfx { class ProjectionUpdaterHolder; } }

// 0x8 bytes, as far as is known
class nw::gfx::ProjectionUpdaterHolder
{
public:
    nw::gfx::ProjectionUpdater* mProjectionUpdater; // 0
    bool mIsOwner; // 4
    u8 unk5[0x3];
};
