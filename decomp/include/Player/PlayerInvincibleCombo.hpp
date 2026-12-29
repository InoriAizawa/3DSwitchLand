#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerInvincibleCombo;
class PlayerSound;
struct S_001A7094;
struct S_C_003D0804_4;

// 0x4 bytes, as far as is known
struct S_C_003D0804_4
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001A7094
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// Counts the enemies that the invincible player beats in a row: the sound climbs, and from the fifth on each gives an extra life.
// 0xc bytes
class PlayerInvincibleCombo
{
public:
    PlayerInvincibleCombo(PlayerSound* sound); // 001A7138
    virtual void add(const sead::Vector3f& pos); // 001A7094 v00
    virtual void reset(); // 001A7088 v04

    s32 mCount; // 4
    PlayerSound* mSound; // 8
};
