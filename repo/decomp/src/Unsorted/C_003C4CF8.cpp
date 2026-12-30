#include "Enemy/PackunFire.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool PackunFire::isEnemyDead()
{
    return al::isDead(this);
}
