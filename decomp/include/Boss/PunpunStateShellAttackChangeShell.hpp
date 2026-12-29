#pragma once

#include "Types.hpp"

class CourseMiniature;
class PunpunStateShellAttackNrvSpinSign;
struct S_00198DF4;
struct S_00198DF4_10;
struct S_00198DF4_10_0;

// 0x2c bytes, as far as is known
struct S_00198DF4
{
    u8 unk0[0xc];
    CourseMiniature* unkC; // C
    S_00198DF4_10* unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    s32 unk24; // 24
    f32 unk28; // 28
};

// 0x10 bytes, as far as is known
struct S_00198DF4_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00198DF4_10
{
    S_00198DF4_10_0* unk0; // 0
};

extern PunpunStateShellAttackNrvSpinSign sPunpunStateShellAttackNrvSpinSign;
