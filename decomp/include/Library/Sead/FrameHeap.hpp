#pragma once

#include "Library/Crt/Printf.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00106030_18;
struct S_00106030_18_8;
struct S_00106030_18_8_0;
struct S_00106030_1C;
struct S_00106030_20;
namespace nn { namespace os { class Thread; } }

// 0x84 bytes, as far as is known
struct S_00106030_20
{
    s32 unk0; // 0
    u8 unk4[0xc];
    sead::SafeString unk10; // 10
    sead::MessageQueue unk18; // 18
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    S_00106030_20* unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    u8 unk68; // 68
    u8 unk69[0x3];
    s32 unk6C; // 6C
    f32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
    s32 unk80; // 80
};

// 0x4 bytes, as far as is known
struct S_00106030_1C
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_00106030_18_8_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0xc bytes, as far as is known
struct S_00106030_18
{
    u8 unk0[0x4];
    S_00106030_18* unk4; // 4
    S_00106030_18_8* unk8; // 8
};

// 0x80 bytes, as far as is known
struct S_00106030_18_8
{
    S_00106030_18_8_0* unk0; // 0
    u8 unk4[0x4c];
    s32 unk50; // 50
    u8 unk54[0x20];
    s32 unk74; // 74
    u8 unk78[0x4];
    s32 unk7C; // 7C
};

extern nn::os::Thread sMainThread;
