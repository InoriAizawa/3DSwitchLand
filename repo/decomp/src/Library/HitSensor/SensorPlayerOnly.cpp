#include "Library/HitSensor/SensorPlayerOnly.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/HitSensorType.hpp"

bool al::isSensorPlayerOnly(al::HitSensor* sensor)
{
    HitSensorType type = sensor->mType;
    if (type != cHitSensorType_Player) type = cHitSensorType_Eye;
    return type;
}
