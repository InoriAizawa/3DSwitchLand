#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }

// 0x40 bytes, as far as is known
struct S_0033FF0C
{
    u8 unk0[0x38];
    s32 unk38; // 38
    nw::snd::internal::SoundArchiveInfoBlock* unk3C; // 3C
};
