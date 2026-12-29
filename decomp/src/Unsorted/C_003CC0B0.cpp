#include "Enemy/KuriboTailSearch.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"

bool KuriboTailSearch::isEnemyDead()
{
    return al::isDead(this);
}
