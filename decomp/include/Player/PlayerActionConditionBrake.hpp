#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionMove_4;
class PlayerInput;
class PlayerProperty;

// The stick was let go within a few frames of a dash at full tilt.
// 0x14 bytes, as far as is known
class PlayerActionConditionBrake : public PlayerActionCondition
{
public:
    PlayerActionConditionBrake(PlayerProperty* property, PlayerInput* input, PlayerActionMove_4* dash); // 002D3F6C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3D58 v08
    virtual void setup(); // 002D3F60 v0C

    PlayerProperty* mProperty; // 4
    PlayerInput* mInput; // 8
    PlayerActionMove_4* mDash; // C
    s32 mValidFrame; // 10
};
