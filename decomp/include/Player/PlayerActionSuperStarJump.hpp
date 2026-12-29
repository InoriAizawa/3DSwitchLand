#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionParts;
class PlayerCollisionSizeChanger;

// The somersault of the invincible player.
// 0x5c bytes, as far as is known
class PlayerActionSuperStarJump : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSuperStarJump, PlayerActionAir);
    PlayerActionSuperStarJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerCollisionSizeChanger* collisionSizeChanger); // 001B8B30
    virtual void setup(); // 001B8AA0 v14
    virtual void end(); // 001B8B2C v18

    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 58
};
