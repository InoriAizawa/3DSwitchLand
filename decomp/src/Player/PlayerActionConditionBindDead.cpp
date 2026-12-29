#include "Player/PlayerActionConditionBindDead.hpp"

#include "Player/PlayerBindPuppetInfo.hpp"

bool PlayerActionConditionBindDead::isMet()
{
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    return bindPuppetInfo->isTouchDamageFloor();
}

PlayerActionConditionBindDead::PlayerActionConditionBindDead(PlayerBindPuppetInfo* bindPuppetInfo)
{
    mBindPuppetInfo = bindPuppetInfo;
}
