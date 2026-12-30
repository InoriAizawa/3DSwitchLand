#include "Player/PlayerActionConditionBindEndSquat.hpp"

#include "Player/PlayerBindPuppetInfo.hpp"

bool PlayerActionConditionBindEndSquat::isMet()
{
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    return bindPuppetInfo->isBindEndSquat();
}

PlayerActionConditionBindEndSquat::PlayerActionConditionBindEndSquat(PlayerBindPuppetInfo* bindPuppetInfo)
{
    mBindPuppetInfo = bindPuppetInfo;
}
