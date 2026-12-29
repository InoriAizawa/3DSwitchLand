#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class FxBase; } }

// An effect on one of the auxiliary buses. Slot 0C ends it, slot 10 works on a frame's samples.
// 0xc bytes, as far as is known
class nw::snd::FxBase
{
public:
    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mLink; // 4
};
