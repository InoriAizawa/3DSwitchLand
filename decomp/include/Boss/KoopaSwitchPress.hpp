#pragma once

#include "Types.hpp"

class KoopaSwitch;
struct S_00142620_68;
struct S_00142680_64;

// 0x10 bytes, as far as is known
struct S_00142620_68
{
    u8 unk0[0xc];
    KoopaSwitch* unkC; // C
};

// 0xc bytes, as far as is known
struct S_00142680_64
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
