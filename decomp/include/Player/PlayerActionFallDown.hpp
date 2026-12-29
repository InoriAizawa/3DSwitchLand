#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerWearBox;

// The player drops out of the course.
// 0xc bytes, as far as is known
class PlayerActionFallDown : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionFallDown, PlayerAction);
    PlayerActionFallDown(PlayerActionParts* parts, PlayerWearBox* wearBox); // 00181284
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00181098 v0C
    virtual void move(); // 00181244 v10
    virtual void setup(); // 001810AC v14
    virtual void end(); // 00181250 v18

    PlayerActionParts* mParts; // 4
    PlayerWearBox* mWearBox; // 8
};
