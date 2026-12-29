#include "Player/PlayerActionConditionTouchCeiling.hpp"

#include "Player/PlayerCollision.hpp"

bool PlayerActionConditionTouchCeiling::isMet()
{
    PlayerCollision* collision = mCollision;
    return collision->isTouchCeiling();
}
