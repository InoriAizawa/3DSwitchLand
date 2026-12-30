#include "Player/PlayerSensorMini.hpp"

#include "Enemy/HitSensor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerMini(al::HitSensor* playerSensor)
{
    s32 figure = field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x0);
    if (figure != 1) figure = 0;
    return figure;
}
