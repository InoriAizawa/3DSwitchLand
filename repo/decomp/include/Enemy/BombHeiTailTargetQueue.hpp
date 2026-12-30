#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BombHeiTailTargetQueue;
struct S_C_003CEC48_60;
struct S_C_003CEC48_74_0;
struct S_C_003CEC48_74_C;

// 0x10 bytes, as far as is known
class BombHeiTailTargetQueue
{
public:
    sead::Vector3f* mBuffer; // 0
    s32 mCapacity; // 4
    s32 mFirst; // 8
    s32 mCount; // C
};

// 0xc bytes, as far as is known
struct S_C_003CEC48_60
{
    s32* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003CEC48_74_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CEC48_74_C
{
    u8 unk0[0x4];
};
