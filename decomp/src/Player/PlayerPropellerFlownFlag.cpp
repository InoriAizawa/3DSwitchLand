#include "Player/PlayerPropellerFlownFlag.hpp"

void PlayerPropellerFlownFlag::setFlown()
{
    mIsFlown = true;
}

PlayerPropellerFlownFlag::PlayerPropellerFlownFlag()
{
    mIsFlown = false;
}

bool PlayerPropellerFlownFlag::isFlown()
{
    return mIsFlown;
}
