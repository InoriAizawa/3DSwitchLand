#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerCollisionSizeChanger;

// The player ducks while running and slides on until the friction has used up the speed.
// 0x10 bytes, as far as is known
class PlayerActionSquatSlide : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSquatSlide, PlayerAction);
    PlayerActionSquatSlide(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger); // 0025211C
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00181938 v0C
    virtual void move(); // 00181AE4 v10
    virtual void setup(); // 0018194C v14
    virtual void end(); // 00181D48 v18

    PlayerActionParts* mParts; // 4
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 8
    s32 mBrakeInvalidFrame; // C
};
