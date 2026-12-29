#include "Enemy/Indy.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool Indy::isEnemyDead()
{
    return al::isDead(this);
}
