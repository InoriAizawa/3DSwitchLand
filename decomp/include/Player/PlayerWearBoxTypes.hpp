#pragma once

#include "Types.hpp"

class PlayerBlockRemoveInfo;
struct S_C_003D0968_10;

// 0x8 bytes, as far as is known
struct S_C_003D0968_10
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class PlayerBlockRemoveInfo
{
public:
    virtual void vf00() {}
    bool mIsAtGoal; // 4
    bool mIsBlowLow; // 5
    u8 unk6[0x2];
};
