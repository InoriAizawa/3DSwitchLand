#pragma once

#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerTrampleJumpKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerFallDistance;

// The jump off something the player landed on; how high it goes depends on the jump button and on whether the player was still going up.
// 0x60 bytes, as far as is known
class PlayerActionTrampleJump : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionTrampleJump, PlayerActionAir);
    PlayerActionTrampleJump(PlayerActionParts* parts, PlayerActionFlag_4* a2, PlayerFallDistance* fallDistance); // 001A7FCC
    virtual void moveCollision(); // 001A7A3C v0C
    virtual void move(); // 001A7FC8 v10
    virtual void setup(); // 001A7A40 v14
    virtual f32 getGravityAccel(); // 0032E294 v20

    PlayerTrampleJumpKind mKind; // 58
    PlayerFallDistance* mFallDistance; // 5C
};
