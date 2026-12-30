#include "Player/PlayerActionCondition.hpp"

#include "Player/PlayerActionConditionStore.hpp"
#include "Player/PlayerActionConditionStored.hpp"

void PlayerActionConditionStored::setup()
{

}

bool PlayerActionConditionStored::isMet()
{
    return mStore->mIsMet;
}

PlayerActionConditionStored::PlayerActionConditionStored(PlayerActionConditionStore* store)
{
    mStore = store;
}
