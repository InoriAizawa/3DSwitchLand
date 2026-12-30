#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionDashFront;
class PlayerInput;
class PlayerProperty;
struct S_C_003D170C_C;

// 0x4 bytes, as far as is known
struct S_C_003D170C_C
{
    u8 unk0[0x4];
};

// Whether the dash button has been held toward the front within the last few frames.
// 0x10 bytes, as far as is known
class PlayerActionConditionDashFront : public PlayerActionCondition
{
public:
    PlayerActionConditionDashFront(PlayerInput* input, PlayerProperty* property); // 002D1F18
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D1E20 v08
    virtual void setup(); // 002D1EF4 v0C

    PlayerInput* mInput; // 4
    PlayerProperty* mProperty; // 8
    s32 mNoDashFrame; // C
};
