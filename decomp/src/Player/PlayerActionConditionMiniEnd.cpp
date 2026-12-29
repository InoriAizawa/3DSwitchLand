#include "Player/PlayerActionConditionMiniEnd.hpp"

#include "Player/PlayerMiniEndTrigger.hpp"

bool PlayerActionConditionMiniEnd::isMet()
{
    PlayerMiniEndTrigger* miniEndTrigger = mMiniEndTrigger;
    return miniEndTrigger->isMiniEnd();
}

PlayerActionConditionMiniEnd::PlayerActionConditionMiniEnd(PlayerMiniEndTrigger* miniEndTrigger)
{
    mMiniEndTrigger = miniEndTrigger;
}
