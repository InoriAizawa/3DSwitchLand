#include "Player/PlayerActionConditionDamage.hpp"

#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSensorTrigger.hpp"

bool PlayerActionConditionDamage::isMet()
{
    bool v2;
    PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
    if (damageInvalidTimer->isInvalid()) {
        v2 = false;
    } else {
        if (!mTrigger->isOn(cPlayerSensorTrigger_Damage)) {
            v2 = mTrigger->isOn(cPlayerCollisionTrigger_DamageFloor);
            if (!v2) return v2;
        }
        v2 = true;
    }
    return v2;
}

PlayerActionConditionDamage::PlayerActionConditionDamage(PlayerTrigger* trigger, PlayerDamageInvalidTimer* damageInvalidTimer)
{
    mTrigger = trigger;
    mDamageInvalidTimer = damageInvalidTimer;
}
