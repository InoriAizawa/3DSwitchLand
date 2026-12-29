#include "Player/PlayerActionConditionBindEndFall.hpp"

#include "Player/PlayerBindPuppetInfo.hpp"

bool PlayerActionConditionBindEndFall::isMet()
{
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    return bindPuppetInfo->isBindEndNormal();
}

PlayerActionConditionBindEndFall::PlayerActionConditionBindEndFall(PlayerBindPuppetInfo* bindPuppetInfo)
{
    mBindPuppetInfo = bindPuppetInfo;
}
