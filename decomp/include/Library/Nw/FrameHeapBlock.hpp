#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class FrameHeapBlock; } } }

// 0x20 bytes, as far as is known
class nw::snd::internal::FrameHeapBlock
{
public:
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x8];
};
