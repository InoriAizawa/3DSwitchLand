#pragma once

#include "Types.hpp"

struct S_0025001C;
struct S_0025001C_;
struct S_0025001C_0;
struct S_0025001C__24;
struct S_00250084;
struct S_00250084_;
struct S_00250084_C;
struct S_00250084_C_0;
struct S_002500D4;
struct S_002500D4_C;
struct S_002501DC;
struct S_002501DC_C;
namespace al { class SoundActionInfo; }

// 0x5c bytes, as far as is known
struct S_0025001C_0
{
    u8 unk0[0x58];
    s32 unk58; // 58
};

// 0x10 bytes, as far as is known
struct S_00250084
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    S_00250084_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00250084_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00250084_C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_002500D4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    S_002500D4_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002500D4_C
{
    al::SoundActionInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002501DC_C
{
    al::SoundActionInfo* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_0025001C_
{
    u8 unk0[0x24];
    S_0025001C__24* unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_0025001C__24
{
    u8 unk0[0x4];
    S_0025001C__24* unk4; // 4
    S_0025001C* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0025001C
{
    S_0025001C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00250084_C
{
    S_00250084_C_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002501DC
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    S_002501DC_C* unkC; // C
};

const char* strrchr(const char* string, s32 character); // 0024FEC0
