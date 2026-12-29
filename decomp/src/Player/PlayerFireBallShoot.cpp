#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Player/PlayerFireBall.hpp"

bool PlayerFireBall::isDead()
{
    return al::isDead(this);
}
