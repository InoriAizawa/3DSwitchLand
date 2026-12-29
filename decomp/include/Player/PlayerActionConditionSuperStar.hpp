#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerSuperStar;

// 0x8 bytes, as far as is known
class PlayerActionConditionSuperStar : public PlayerActionCondition
{
public:
    PlayerActionConditionSuperStar(PlayerSuperStar* superStar); // 002D27CC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D27BC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerSuperStar* mSuperStar; // 4
};
