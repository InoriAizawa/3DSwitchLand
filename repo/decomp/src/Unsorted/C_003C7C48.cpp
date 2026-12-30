#include "Enemy/BoomerangBros.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool BoomerangBros::isEnemyDead()
{
    return al::isDead(this);
}
