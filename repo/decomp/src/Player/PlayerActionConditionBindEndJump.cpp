#include "Player/PlayerActionConditionBindEndJump.hpp"

#include "Player/PlayerBindPuppetInfo.hpp"
#include "Types.hpp"

bool PlayerActionConditionBindEndJump::isMet()
{
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    s32 bindEndParam = (s32)bindPuppetInfo->getBindEndParam();
    if (bindEndParam != 0) bindEndParam = 1;
    return bindEndParam;
}

PlayerActionConditionBindEndJump::PlayerActionConditionBindEndJump(PlayerBindPuppetInfo* bindPuppetInfo)
{
    mBindPuppetInfo = bindPuppetInfo;
}
