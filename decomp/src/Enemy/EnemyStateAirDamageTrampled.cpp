#include "Enemy/EnemyStateAirDamageTrampled.hpp"

#include "Types.hpp"

bool EnemyStateAirDamageTrampled::isTrampled()
{
    return true;
}

const char* EnemyStateAirDamageTrampled::getFallActionName()
{
    return NULL;
}

const char* EnemyStateAirDamageTrampled::getLandActionName()
{
    return "PressDownLand";
}

const char* EnemyStateAirDamageTrampled::getStartActionName()
{
    return "PressDown";
}
