#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerProperty;
class PlayerWaterHeightChecker;

// Is met near the water's surface, but only once the player was rising.
// 0x10 bytes, as far as is known
class PlayerActionConditionWaterSurface : public PlayerActionCondition
{
public:
    PlayerActionConditionWaterSurface(PlayerWaterHeightChecker* waterHeightChecker, PlayerProperty* property); // 001BACFC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001BAC54 v08
    virtual void setup(); // 001BACF0 v0C

    PlayerWaterHeightChecker* mWaterHeightChecker; // 4
    PlayerProperty* mProperty; // 8
    bool mIsRisen; // C
    u8 unkD[0x3];
};
