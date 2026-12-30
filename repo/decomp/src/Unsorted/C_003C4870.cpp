#include "Enemy/HammerBros.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool HammerBros::isEnemyDead()
{
    return al::isDead(this);
}
