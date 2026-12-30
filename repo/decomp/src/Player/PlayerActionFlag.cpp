#include "Player/PlayerActionFlag.hpp"

PlayerActionFlag::PlayerActionFlag()
{
    mIsOn = false;
}

bool PlayerActionFlag::isOn()
{
    return mIsOn;
}
