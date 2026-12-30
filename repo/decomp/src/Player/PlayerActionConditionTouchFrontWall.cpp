#include "Player/PlayerActionConditionTouchFrontWall.hpp"

#include "Player/PlayerCollision.hpp"

bool PlayerActionConditionTouchFrontWall::isMet()
{
    PlayerCollision* collision = mCollision;
    return collision->isTouchFrontWall();
}

PlayerActionConditionTouchFrontWall::PlayerActionConditionTouchFrontWall(PlayerCollision* collision)
{
    mCollision = collision;
}
