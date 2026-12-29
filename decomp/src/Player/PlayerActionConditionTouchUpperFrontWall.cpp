#include "Player/PlayerActionConditionTouchUpperFrontWall.hpp"

#include "Player/PlayerCollision.hpp"

bool PlayerActionConditionTouchUpperFrontWall::isMet()
{
    PlayerCollision* collision = mCollision;
    return collision->isTouchUpperFrontWall();
}

PlayerActionConditionTouchUpperFrontWall::PlayerActionConditionTouchUpperFrontWall(PlayerCollision* collision)
{
    mCollision = collision;
}
