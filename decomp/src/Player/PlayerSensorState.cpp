#include "Player/PlayerSensorState.hpp"

#include "Enemy/HitSensor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerSensorOnGround(al::HitSensor* playerSensor)
{
    s32 stateInfo = field<s32>(playerSensor->mParentActor, 0x98);
    return vcall<bool>(stateInfo, 0x0);
}

bool rp::isPlayerDamaged(al::HitSensor* playerSensor)
{
    return field<s8>(playerSensor->mParentActor, 0x139);
}
