#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;

// Pushing against a wall: the player faces it and presses on with a small speed.
// 0x8 bytes, as far as is known
class PlayerActionPush : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionPush, PlayerAction);
    PlayerActionPush(PlayerActionParts* parts); // 001A4940
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 001A4758 v0C
    virtual void move(); // 001A47CC v10
    virtual void setup(); // 001A476C v14
    virtual void end(); // 001A4920 v18

    PlayerActionParts* mParts; // 4
};
