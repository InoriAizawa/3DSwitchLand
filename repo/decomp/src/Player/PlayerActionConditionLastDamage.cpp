#include "Player/PlayerActionConditionLastDamage.hpp"

#include "Player/PlayerActionBind_C.hpp"
#include "Player/PlayerDamageKeeper.hpp"

bool PlayerActionConditionLastDamage::isMet()
{
    PlayerActionBind_C* bind = mBind;
    if (bind) {
        bool isEnableEnd = bind->isEnableEnd();
        if (!isEnableEnd) return isEnableEnd;
    }
    PlayerDamageKeeper* damageKeeper = mDamageKeeper;
    return damageKeeper->isLastDamage();
}

PlayerActionConditionLastDamage::PlayerActionConditionLastDamage(PlayerDamageKeeper* damageKeeper, PlayerActionBind_C* bind)
{
    mDamageKeeper = damageKeeper;
    mBind = bind;
}
