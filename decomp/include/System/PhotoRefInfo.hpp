#pragma once

#include "System/PhotoFileReader.hpp"
#include "Types.hpp"

class C_003DAD44;
struct S_C_003DAD44_0;
struct S_C_003DAD44_4;
struct S_C_003DAD44_4_2C;

// 0xc bytes, as far as is known
struct S_C_003DAD44_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_C_003DAD44_4
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x10];
    S_C_003DAD44_4_2C* unk2C; // 2C
};

// 0x18 bytes, as far as is known
struct S_C_003DAD44_4_2C
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x30 bytes, as far as is known
class C_003DAD44 : public PhotoFileReader
{
public:
    C_003DAD44();
};
