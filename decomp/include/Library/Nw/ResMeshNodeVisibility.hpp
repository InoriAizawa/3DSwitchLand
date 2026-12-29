#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResMeshNodeVisibility; } }

// 0x8 bytes, as far as is known
class nw::gfx::ResMeshNodeVisibility
{
public:
    s32 mNameOffset; // 0
    bool mIsVisible; // 4
    u8 unk5[0x3];
};
