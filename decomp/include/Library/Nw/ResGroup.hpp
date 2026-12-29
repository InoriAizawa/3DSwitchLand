#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class ResGroup; } }

// The names of the panes follow it, 16 characters each.
// 0x1c bytes, as far as is known
class nw::lyt::ResGroup
{
public:
    u32 mKind; // 0
    u32 mSize; // 4
    char mName[16]; // 8
    u16 mPaneNum; // 18
    u8 unk1A[0x2];
};
