#pragma once

#include "Types.hpp"

struct S_0034180C;

// 0x14 bytes, as far as is known
struct S_0034180C
{
    u8 unk0[0x4];
    S_0034180C* unk4; // 4
    u8 unk8[0x8];
    u16 unk10; // 10
    u8 unk12[0x2];
};

namespace nw { namespace snd { namespace internal { void* getBankInfoBlock(void* bankFile); } } } // 0034180C
