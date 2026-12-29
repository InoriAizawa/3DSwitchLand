#include "Player/PlayerActor.hpp"

void PlayerActor::onDamage()
{
    mIsDamaged = true;
}

void PlayerActor::onLastDamage()
{
    mIsDamaged = true;
}
