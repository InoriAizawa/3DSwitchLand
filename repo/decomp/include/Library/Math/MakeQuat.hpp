#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001EBA40;
struct S_0024AE00;
struct S_0024AE00_8;

// 0xc bytes, as far as is known
struct S_0024AE00
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_0024AE00_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0024AE00_8
{
    S_001EBA40* unk0; // 0
};

void makeQuat(sead::Quatf* out, sead::Matrix34f* matrix); // 0024AE38
