#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionEnd;
class PlayerActionConditionActionEndFall;
class PlayerCollision;

// 0x4 bytes, as far as is known
class IUsePlayerActionEnd
{
public:
    virtual bool isEnd() = 0; // v00

};

// The action, a roll, is over in the air.
// 0xc bytes, as far as is known
class PlayerActionConditionActionEndFall : public PlayerActionCondition
{
public:
    PlayerActionConditionActionEndFall(IUsePlayerActionEnd* action, PlayerCollision* collision); // 00251EF4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D30F4 v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerActionEnd* mAction; // 4
    PlayerCollision* mCollision; // 8
};
