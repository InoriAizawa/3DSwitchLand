#pragma once

#include "Types.hpp"

struct S_002401D4_0;
struct S_0033F514_38;

// 0x28 bytes, as far as is known
struct S_002401D4_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x8 bytes, as far as is known
struct S_0033F514_38
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace nw { namespace snd { namespace internal { const char* getSoundArchiveString(S_0033F514_38* stringBlock, s32 stringId); } } } // 0033F62C
