#pragma once

#include "Player/PlayerActionLand.hpp"

class PlayerActionParts;
class PlayerCollisionSizeChanger;
class PlayerStandUpChecker;

// Landing after the player has run into a wall in a jump; stays small if there is no room above.
// 0x1c bytes, as far as is known
class PlayerActionWallHitLand : public PlayerActionLand
{
public:
    PlayerActionWallHitLand(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerStandUpChecker* standUpChecker); // 0019DD68
    virtual void setup(); // 0019DC80 v14
    virtual void end(); // 0019DD48 v18

    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 14
    PlayerStandUpChecker* mStandUpChecker; // 18
};
