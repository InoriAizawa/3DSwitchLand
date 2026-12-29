#pragma once

#include "Types.hpp"

class PunpunStateMove;
class PunpunStateShellAttackNrvChangeShell;
struct S_00199388;
struct S_00199388_14;
struct S_00199388_14_3C;
struct S_00199388_14_3C_0;

// 0x40 bytes, as far as is known
struct S_00199388_14
{
    u8 unk0[0x34];
    s32 unk34; // 34
    u8 unk38[0x4];
    S_00199388_14_3C* unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_00199388_14_3C
{
    S_00199388_14_3C_0* unk0; // 0
};

// 0x1d bytes, as far as is known
struct S_00199388_14_3C_0
{
    u8 unk0[0x1c];
    u8 unk1C; // 1C
};

// 0x1c bytes, as far as is known
struct S_00199388
{
    u8 unk0[0x14];
    S_00199388_14* unk14; // 14
    PunpunStateMove* unk18; // 18
};

extern PunpunStateShellAttackNrvChangeShell sPunpunStateShellAttackNrvChangeShell;
