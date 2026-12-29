#pragma once

#include "Types.hpp"

class DemoStarterNrvEnd;
class DemoStarterNrvStart;
class PlayerPuppet;
struct S_00118D3C_0;
struct S_00118D3C_0_A4;
struct S_00118D3C_0_A4_0;
struct S_001952BC_;
struct S_001952BC_30;
struct S_001952BC_30_0;
struct S_001952BC_30_0_0;
struct S_001952BC_3C;
struct S_001952BC_3C_0;

// 0xa8 bytes, as far as is known
struct S_00118D3C_0
{
    u8 unk0[0xa4];
    S_00118D3C_0_A4* unkA4; // A4
};

// 0x8 bytes, as far as is known
struct S_00118D3C_0_A4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001952BC_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001952BC_30
{
    S_001952BC_30_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001952BC_30_0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001952BC_3C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_001952BC_3C
{
    S_001952BC_3C_0* unk0; // 0
    u8 unk4[0x28];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
    const char* unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_00118D3C_0_A4
{
    S_00118D3C_0_A4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001952BC_30_0
{
    S_001952BC_30_0_0* unk0; // 0
};

namespace rp { void hidePuppet(PlayerPuppet* puppet); } // 002281B0

extern DemoStarterNrvStart sDemoStarterNrvStart;
extern DemoStarterNrvEnd sDemoStarterNrvEnd;
