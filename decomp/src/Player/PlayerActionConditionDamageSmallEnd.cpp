#include "Player/PlayerActionConditionDamageSmallEnd.hpp"

#include "Player/PlayerActionConditionActionEndFall.hpp"

bool PlayerActionConditionDamageSmallEnd::isMet()
{
    IUsePlayerActionEnd* damageSmall = mDamageSmall;
    return damageSmall->isEnd();
}

PlayerActionConditionDamageSmallEnd::PlayerActionConditionDamageSmallEnd(IUsePlayerActionEnd* damageSmall)
{
    mDamageSmall = damageSmall;
}
