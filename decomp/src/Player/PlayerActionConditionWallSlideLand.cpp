#include "Player/PlayerActionConditionWallSlideLand.hpp"

#include "Player/PlayerCollision.hpp"

bool PlayerActionConditionWallSlideLand::isMet()
{
    PlayerCollision* collision = mCollision;
    return collision->isOnGround();
}

PlayerActionConditionWallSlideLand::PlayerActionConditionWallSlideLand(PlayerCollision* collision)
{
    mCollision = collision;
}
