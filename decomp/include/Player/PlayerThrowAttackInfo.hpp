#pragma once

#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

class PlayerThrowAttackInfo;
struct S_00162D8C;
struct S_00162D8C_;
struct S_00162D8C_0;
struct S_00162D8C__0;

// 0x38 bytes, as far as is known
struct S_00162D8C__0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x48 bytes, as far as is known
struct S_00162D8C_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

// 0x4 bytes, as far as is known
struct S_00162D8C_
{
    S_00162D8C__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00162D8C
{
    S_00162D8C_0* unk0; // 0
};

// 0x10 bytes, as far as is known
class PlayerThrowAttackInfo
{
public:
    const char* mAnimName; // 0
    f32 mThrowFrame; // 4
    f32 mCancelFrame; // 8
    PlayerFigure mFigure; // C
};
