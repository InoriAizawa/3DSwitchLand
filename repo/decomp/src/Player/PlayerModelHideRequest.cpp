#include "Player/PlayerModelHideSwitch.hpp"


void PlayerModelHideSwitch::hide()
{
    mIsHide = true;
}

void PlayerModelHideSwitch::show()
{
    mIsHide = false;
}

bool PlayerModelHideSwitch::isHide()
{
    return mIsHide;
}
