#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_002DAA1C_C;
struct S_002E1600;
struct S_002E1600_1C;
struct S_002E22A0_;
struct S_C_003D6484_8;

// 0x28 bytes, as far as is known
struct S_002DAA1C_C
{
    u8 unk0[0x24];
    f32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_002E1600_1C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_002E22A0_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_002E1600
{
    u8 unk0[0xc];
    s32 unkC; // C
    S_C_003D6484_8* unk10; // 10
    sead::ListNode unk14; // 14
    S_002E1600_1C* unk1C; // 1C
    s32 unk20; // 20
};
