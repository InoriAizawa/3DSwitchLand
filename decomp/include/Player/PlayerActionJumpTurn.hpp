#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;

// The high jump right after a turn of the running player.
// 0x8 bytes, as far as is known
class PlayerActionJumpTurn : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionJumpTurn, PlayerAction);
    PlayerActionJumpTurn(PlayerActionParts* parts); // 00197B88
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00197840 v0C
    virtual void move(); // 001979E8 v10
    virtual void setup(); // 00197854 v14
    virtual void end(); // 00197B38 v18
    void updateHorizontalVelocity(sead::Vector3f* velocity); // 001974D0
    void updateVerticalVelocity(sead::Vector3f* velocity); // 0019772C

    PlayerActionParts* mParts; // 4
};
