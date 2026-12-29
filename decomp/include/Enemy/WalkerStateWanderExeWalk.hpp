#pragma once

#include "Types.hpp"

struct S_00186484;
struct S_00186484_3C;
struct S_00186484_3C_0;
struct S_0027B0B0;
namespace al { class CameraParamVision; }

// 0x40 bytes, as far as is known
struct S_00186484
{
    S_0027B0B0* unk0; // 0
    u8 unk4[0xc];
    al::CameraParamVision* unk10; // 10
    u8 unk14[0x8];
    s32 unk1C; // 1C
    f32 unk20; // 20
    u8 unk24[0x18];
    S_00186484_3C* unk3C; // 3C
};

// 0x8 bytes, as far as is known
struct S_00186484_3C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_00186484_3C
{
    S_00186484_3C_0* unk0; // 0
    u8 unk4[0x2c];
    const char* unk30; // 30
};
