#include "Player/PlayerActionConditionTrigger.hpp"

#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Types.hpp"

PlayerActionConditionTrigger::PlayerActionConditionTrigger(PlayerTrigger* trigger, s32 collisionTrigger)
{
    mIsSensorTrigger = false;
    mSensorTrigger = 3;
    mTrigger = trigger;
    mCollisionTrigger = collisionTrigger;
}

bool PlayerActionConditionTrigger::isMet()
{
    PlayerTrigger* trigger = mTrigger;
    if (!mIsSensorTrigger) return trigger->isOn((PlayerCollisionTrigger)mCollisionTrigger);
    return trigger->isOn((PlayerSensorTrigger)mSensorTrigger);
}
