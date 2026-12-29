#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ViewUpdater; } }
namespace nw { namespace gfx { class ViewUpdaterHolder; } }

// 0x8 bytes, as far as is known
class nw::gfx::ViewUpdaterHolder
{
public:
    nw::gfx::ViewUpdater* mViewUpdater; // 0
    bool mIsOwner; // 4
    u8 unk5[0x3];
};
