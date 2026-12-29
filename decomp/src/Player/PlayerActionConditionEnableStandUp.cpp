#include "Player/PlayerActionConditionEnableStandUp.hpp"

#include "Player/PlayerStandUpChecker.hpp"

bool PlayerActionConditionEnableStandUp::isMet()
{
    PlayerStandUpChecker* standUpChecker = mStandUpChecker;
    return standUpChecker->isEnableStandUp();
}

PlayerActionConditionEnableStandUp::PlayerActionConditionEnableStandUp(PlayerStandUpChecker* standUpChecker)
{
    mStandUpChecker = standUpChecker;
}
