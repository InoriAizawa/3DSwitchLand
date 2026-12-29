#include "Player/PlayerActionConditionFlag.hpp"

#include "Player/PlayerActionFlag.hpp"

bool PlayerActionConditionFlag::isMet()
{
    PlayerActionFlag* flag = mFlag;
    return flag->isOn();
}

PlayerActionConditionFlag::PlayerActionConditionFlag(PlayerActionFlag* flag)
{
    mFlag = flag;
}
