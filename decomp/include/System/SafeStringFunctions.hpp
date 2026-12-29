#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001090CC;
struct S_001090CC_4;
struct S_0027B394;
struct S_0027B394_4;
struct S_002DD2E4;
struct S_002DD2E4_4;
struct S_0039E0F4;

// 0x80 bytes, as far as is known
struct S_001090CC_4
{
    u8 unk0; // 0
    u8 unk1[0x7e];
    u8 unk7F; // 7F
};

// 0x8c bytes, as far as is known
struct S_001090CC
{
    s32 unk0; // 0
    S_001090CC_4* unk4; // 4
    s32 unk8; // 8
    S_001090CC_4 unkC; // C
};

// 0x40 bytes, as far as is known
struct S_0027B394_4
{
    u8 unk0; // 0
    u8 unk1[0x3e];
    u8 unk3F; // 3F
};

// 0xec bytes, as far as is known
struct S_0027B394
{
    s32 unk0; // 0
    S_0027B394_4* unk4; // 4
    s32 unk8; // 8
    S_0027B394_4 unkC; // C
    u8 unk4C[0x98];
    s32 unkE4; // E4
    u8 unkE8; // E8
    u8 unkE9[0x3];
};

// 0x100 bytes, as far as is known
struct S_002DD2E4_4
{
    u8 unk0; // 0
    u8 unk1[0xfe];
    u8 unkFF; // FF
};

// 0x110 bytes, as far as is known
struct S_002DD2E4
{
    s32 unk0; // 0
    S_002DD2E4_4* unk4; // 4
    s32 unk8; // 8
    S_002DD2E4_4 unkC; // C
    u8 unk10C; // 10C
    u8 unk10D[0x3];
};

// 0xc bytes, as far as is known
struct S_0039E0F4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

S_001090CC* func_001090CC(S_001090CC* a0, const sead::SafeString& a1); // 001090CC
void func_001EC3E0(); // 001EC3E0
sead::FixedSafeString<64>* func_0025590C(sead::FixedSafeString<64>* string); // 0025590C
S_0027B394* func_0027B394(S_0027B394* a0, const sead::SafeString& a1); // 0027B394
void func_002DD2E4(S_002DD2E4* a0); // 002DD2E4
void func_002DDC58(); // 002DDC58
void func_002DDC5C(); // 002DDC5C
void func_0039A8B4(sead::FixedSafeString<256>* a0); // 0039A8B4

extern u8 data_003D9CBC[];
extern u8 data_003D9CD0[];
extern u8 data_003DA224[];
