#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerGroundSpeedAverage;

// 0xc bytes, as far as is known
class PlayerActionWait : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionWait, PlayerAction);
    PlayerActionWait(PlayerActionParts* parts, PlayerGroundSpeedAverage* groundSpeedAverage); // 00174C10
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 001749D4 v0C
    virtual void move(); // 00174AB0 v10
    virtual void setup(); // 001749E8 v14
    virtual void end(); // 00174BD8 v18

    PlayerActionParts* mParts; // 4
    PlayerGroundSpeedAverage* mGroundSpeedAverage; // 8
};
