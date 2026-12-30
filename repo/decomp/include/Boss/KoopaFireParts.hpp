#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KoopaFireNrvFly;

// 0x10 bytes, as far as is known
struct S_0031F12C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

extern KoopaFireNrvFly sKoopaFireNrvFly;
extern sead::Vector3f sKoopaFireCheckOffset;
