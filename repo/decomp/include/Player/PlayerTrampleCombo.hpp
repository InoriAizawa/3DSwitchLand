#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerSound;
class PlayerTrampleCombo;
struct S_00155068;
struct S_C_003C9804_4;

// 0x4 bytes, as far as is known
struct S_C_003C9804_4
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00155068
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// How many enemies the player has trampled without landing; from the fifth on, each gives a life.
// 0xc bytes
class PlayerTrampleCombo
{
public:
    PlayerTrampleCombo(PlayerSound* sound); // 0015510C
    virtual void countUp(const sead::Vector3f& position); // 00155068 v00
    virtual void reset(); // 0015505C v04

    s32 mCount; // 4
    PlayerSound* mSound; // 8
};
