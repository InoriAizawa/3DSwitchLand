#pragma once

#include "Types.hpp"

struct S_001BB4C8_0;
struct S_001BB4C8_60;
struct S_001C25D0_0;
struct S_001C25D0_48;
struct S_001C25D0_48_0;
struct S_001C25E4_;
struct S_001E176C_0;
struct S_001E176C_4;
struct S_003305F8_0;
struct S_003305F8_24;
struct S_003305F8_24_0;

// 0x14 bytes, as far as is known
struct S_001BB4C8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_001E176C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001C25D0_48_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001C25E4_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x5c bytes, as far as is known
struct S_003305F8_0
{
    u8 unk0[0x58];
    s32 unk58; // 58
};

// 0x28 bytes, as far as is known
struct S_001C25D0_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x14 bytes, as far as is known
struct S_003305F8_24_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001BB4C8_60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001C25D0_48
{
    S_001C25D0_48_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003305F8_24
{
    S_003305F8_24_0* unk0; // 0
};

// 0x98 bytes, as far as is known
struct S_001E176C_4
{
    u8 unk0[0x94];
    s32 unk94; // 94
};

namespace nw { namespace snd { bool writeSequenceGlobalVariable(s32 varNo, s32 value); } } // 001E1858

extern s32 cInvalidSoundPlayerId;
