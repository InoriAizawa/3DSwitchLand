#include "Player/PlayerActionConditionUpperPunch.hpp"

#include "Player/PlayerUpperPunchTimer.hpp"

bool PlayerActionConditionUpperPunch::isMet()
{
    PlayerUpperPunchTimer* upperPunchTimer = mUpperPunchTimer;
    return upperPunchTimer->isActive();
}

PlayerActionConditionUpperPunch::PlayerActionConditionUpperPunch(PlayerUpperPunchTimer* upperPunchTimer)
{
    mUpperPunchTimer = upperPunchTimer;
}
