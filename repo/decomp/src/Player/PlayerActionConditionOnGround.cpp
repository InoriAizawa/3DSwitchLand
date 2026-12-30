#include "Player/PlayerActionConditionOnGround.hpp"

#include "Player/PlayerCollision.hpp"

bool PlayerActionConditionOnGround::isMet()
{
    PlayerCollision* collision = mCollision;
    return collision->isOnGround();
}
