#include "Enemy/KuriboTail.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool KuriboTail::isEnemyDead()
{
    return al::isDead(this);
}
