#include "Player/PlayerActionConditionFallFar.hpp"

#include "Player/PlayerFallDistance.hpp"

bool PlayerActionConditionFallFar::isMet()
{
    PlayerFallDistance* fallDistance = mFallDistance;
    return fallDistance->isFar();
}

PlayerActionConditionFallFar::PlayerActionConditionFallFar(PlayerFallDistance* fallDistance)
{
    mFallDistance = fallDistance;
}
