#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0018206C_4;
struct S_0018206C_8;

// 0x4 bytes, as far as is known
struct S_0018206C_8
{
    s32* unk0; // 0
};

// 0x60 bytes, as far as is known
struct S_0018206C_4
{
    u8 unk0[0x30];
    sead::Matrix34f unk30; // 30
};
