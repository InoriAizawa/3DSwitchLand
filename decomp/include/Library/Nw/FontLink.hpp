#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class FontLink; } }

// 0x90 bytes, as far as is known
class nw::lyt::FontLink
{
public:
    nw::ut::internal::LinkListNode mNode; // 0
    char mName[128]; // 8
    nw::font::ResFont* mFont; // 88
    bool mIsOwned; // 8C
    u8 unk8D[0x3];
};
