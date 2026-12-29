#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerArrowChecker;
class PlayerInput;
class PlayerProperty;

// The ground pound was pressed and there is enough room below the player.
// 0x10 bytes, as far as is known
class PlayerActionConditionHipDrop : public PlayerActionCondition
{
public:
    PlayerActionConditionHipDrop(PlayerInput* input, PlayerProperty* property, PlayerArrowChecker* arrowChecker); // 002D3B1C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3A3C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerProperty* mProperty; // 8
    PlayerArrowChecker* mArrowChecker; // C
};
