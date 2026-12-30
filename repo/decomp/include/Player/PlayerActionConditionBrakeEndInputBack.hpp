#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionBrake_4;
class PlayerActionConditionBrakeEndInputBack;
class PlayerInput;
class PlayerProperty;
struct S_002D2A7C;

// 0x4 bytes, as far as is known
struct S_002D2A7C
{
    s32* unk0; // 0
};

// Whether the brake is over and the stick still points back.
// 0x10 bytes, as far as is known
class PlayerActionConditionBrakeEndInputBack : public PlayerActionCondition
{
public:
    PlayerActionConditionBrakeEndInputBack(PlayerInput* input, PlayerProperty* property, PlayerActionBrake_4* brake); // 002D2A7C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2A48 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerProperty* mProperty; // 8
    PlayerActionBrake_4* mBrake; // C
};
