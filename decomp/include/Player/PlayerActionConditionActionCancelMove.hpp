#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionCancel;
class PlayerActionConditionActionCancelMove;
class PlayerCollision;
class PlayerInput;

// 0x4 bytes, as far as is known
class IUsePlayerActionCancel
{
public:
    virtual bool isEnableCancel() = 0; // v00

};

// The action may be cut short, the stick is moved and the player is on the ground.
// 0x10 bytes, as far as is known
class PlayerActionConditionActionCancelMove : public PlayerActionCondition
{
public:
    PlayerActionConditionActionCancelMove(PlayerInput* input, PlayerCollision* collision, IUsePlayerActionCancel* action); // 002D3C38
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3BDC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerCollision* mCollision; // 8
    IUsePlayerActionCancel* mAction; // C
};
