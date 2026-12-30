#include "Enemy/Teresa.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool Teresa::isEnemyDead()
{
    return al::isDead(this);
}
