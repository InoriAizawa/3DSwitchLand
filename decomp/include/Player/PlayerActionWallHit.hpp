#pragma once

#include "Player/PlayerActionBrakeAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerAction;
class PlayerActionParts;
class PlayerActionWallHit;
class PlayerCollisionSizeChanger;
struct S_0018F0EC_0;

// 0xc bytes, as far as is known
struct S_0018F0EC_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The player ran into a wall and is thrown back a bit.
// 0x14 bytes, as far as is known
class PlayerActionWallHit : public PlayerActionBrakeAnim
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionWallHit, PlayerAction);
    PlayerActionWallHit(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger); // 0018F0EC
    virtual void move(); // 00196DDC v10
    virtual void setup(); // 0018EFF4 v14
    virtual void end(); // 0018F0DC v18

    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 10
};
