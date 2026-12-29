#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_003901FC;
struct S_003901FC_;
struct S_00390534;
struct S_00390534_;

// 0x10 bytes, as far as is known
struct S_00390534_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_003901FC_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x820 bytes, as far as is known
struct S_003901FC
{
    S_003901FC* unk0; // 0
    S_003901FC* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    u8 unk2C[0x4];
    u8 unk30; // 30
    u8 unk31[0x7df];
    s32 unk810; // 810
    u8 unk814[0x8];
    s32 unk81C; // 81C
};

// 0x820 bytes, as far as is known
struct S_00390534
{
    S_00390534* unk0; // 0
    S_00390534* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    u8 unk2C[0x4];
    u8 unk30; // 30
    u8 unk31[0x7df];
    s32 unk810; // 810
    u8 unk814[0x8];
    s32 unk81C; // 81C
};

void glGetIntegerv(s32 name, s32* params); // 0038F9E8
void glTexParameterfv(s32 target, s32 name, f32* values); // 003901FC
void glTexParameteriv(s32 target, s32 name, s32* values); // 00390534
void glUniform1f(s32 location, f32 x); // 00390818
void glUniform2i(s32 location, s32 x, s32 y); // 00390848
void glViewport(s32 x, s32 y, s32 width, s32 height); // 003908B0
void nngxAdd3DCommandNoCacheFlush(void* buffer, s32 size); // 00390B78
