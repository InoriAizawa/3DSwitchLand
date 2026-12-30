#pragma once

#include "Types.hpp"

class PeachNrvCaptivityWaitL;
class PeachNrvCaptivityWaitR;
struct S_00346AD8;
struct S_00346AD8_0;
struct S_00346AD8_0_64;
struct S_00346AEC;
struct S_00346C14;
struct S_00346C14_0;
struct S_00346C14_0_64;
struct S_00346C28;
struct S_00346D48;
struct S_00346D48_0;
struct S_00346D48_0_64;

// 0x4 bytes, as far as is known
struct S_00346AD8
{
    S_00346AD8_0* unk0; // 0
};

// 0x68 bytes, as far as is known
struct S_00346AD8_0
{
    u8 unk0[0x64];
    S_00346AD8_0_64* unk64; // 64
};

// 0x21 bytes, as far as is known
struct S_00346AD8_0_64
{
    u8 unk0[0x20];
    u8 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00346AEC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00346C14
{
    S_00346C14_0* unk0; // 0
};

// 0x68 bytes, as far as is known
struct S_00346C14_0
{
    u8 unk0[0x64];
    S_00346C14_0_64* unk64; // 64
};

// 0x21 bytes, as far as is known
struct S_00346C14_0_64
{
    u8 unk0[0x20];
    u8 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00346C28
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00346D48
{
    S_00346D48_0* unk0; // 0
};

// 0x68 bytes, as far as is known
struct S_00346D48_0
{
    u8 unk0[0x64];
    S_00346D48_0_64* unk64; // 64
};

// 0x21 bytes, as far as is known
struct S_00346D48_0_64
{
    u8 unk0[0x20];
    u8 unk20; // 20
};

extern PeachNrvCaptivityWaitL sPeachNrvCaptivityWaitL;
extern PeachNrvCaptivityWaitR sPeachNrvCaptivityWaitR;
