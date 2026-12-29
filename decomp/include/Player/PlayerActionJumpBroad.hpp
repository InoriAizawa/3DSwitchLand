#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerJumpBroadParam;

// The long jump out of a crouch while running.
// 0xc bytes, as far as is known
class PlayerActionJumpBroad : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionJumpBroad, PlayerAction);
    PlayerActionJumpBroad(PlayerActionParts* parts, PlayerJumpBroadParam* param); // 00196830
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 001963F4 v0C
    virtual void move(); // 001965C8 v10
    virtual void setup(); // 00196408 v14
    virtual void end(); // 0019681C v18

    PlayerActionParts* mParts; // 4
    PlayerJumpBroadParam* mParam; // 8
};
