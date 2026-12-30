#include "Enemy/Hoppun.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool Hoppun::isEnemyDead()
{
    return al::isDead(this);
}
