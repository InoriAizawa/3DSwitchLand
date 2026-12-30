#include "Player/PlayerVerticalLimitSkipFlag.hpp"

void PlayerVerticalLimitSkipFlag::on()
{
    mIsOn = true;
}

void PlayerVerticalLimitSkipFlag::off()
{
    mIsOn = false;
}

bool PlayerVerticalLimitSkipFlag::isOn()
{
    return mIsOn;
}
