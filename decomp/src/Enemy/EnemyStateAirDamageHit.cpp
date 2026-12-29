#include "Enemy/EnemyStateAirDamageHit.hpp"


const char* EnemyStateAirDamageHit::getFallActionName()
{
    return "AirDownFall";
}

const char* EnemyStateAirDamageHit::getLandActionName()
{
    return "AirDownLand";
}

const char* EnemyStateAirDamageHit::getStartActionName()
{
    return "AirDownStart";
}
