#pragma once

#include "Types.hpp"

class PlayerTrigger;
class PlayerUpperPunchTimer;
struct S_001981B8;
struct S_001981B8_4;

// 0x8 bytes, as far as is known
struct S_001981B8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001981B8_4
{
    u8 unk0[0x4];
};

// Counts five frames after the player has hit something from below.
// 0x8 bytes
class PlayerUpperPunchTimer
{
public:
    PlayerUpperPunchTimer(); // 00198208
    virtual void start(s32 frameNum); // 001981AC v00
    virtual bool isActive(); // 0032D730 v04
    void update(PlayerTrigger* trigger); // 001981B8

    s32 mFrame; // 4
};
