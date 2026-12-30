#pragma once

#include "Types.hpp"

class IUsePlayerDamage;
class PlayerActionGraph;
class PlayerDamageInvalidTimer;
class PlayerDamageJudge;
class PlayerDamageKeeper;
class PlayerEffect;
class PlayerTrigger;
class PlayerWearBox;
struct S_0018F99C_14;
struct S_0018F99C_18;
struct S_0018F99C_18_0;
struct S_0018F99C_8;
struct S_0018F99C_8_0;

// 0x8 bytes, as far as is known
struct S_0018F99C_8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0018F99C_18_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0018F99C_8
{
    S_0018F99C_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018F99C_14
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0018F99C_18
{
    S_0018F99C_18_0* unk0; // 0
};

// 0x1c bytes, as far as is known
class PlayerDamageJudge
{
public:
    PlayerDamageJudge(PlayerActionGraph* actionGraph, PlayerTrigger* trigger, PlayerWearBox* wearBox, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerEffect* effect, PlayerDamageKeeper* damageKeeper); // 0018FB68
    void update(); // 0018FA50
    void damage(); // 0018F99C

    PlayerActionGraph* mActionGraph; // 0
    PlayerTrigger* mTrigger; // 4
    PlayerWearBox* mWearBox; // 8
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // C
    PlayerEffect* mEffect; // 10
    PlayerDamageKeeper* mDamageKeeper; // 14
    IUsePlayerDamage* mListener; // 18
};
