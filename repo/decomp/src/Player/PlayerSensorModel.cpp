#include "Player/PlayerSensorModel.hpp"

#include "Enemy/HitSensor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerHideSilhouette(al::HitSensor* playerSensor)
{
    s32 modelHolder = field<s32>(playerSensor->mParentActor, 0xA4);
    return vcall<bool>(modelHolder, 0x18);
}

bool rp::isPlayerHideModel(al::HitSensor* playerSensor)
{
    s32 modelHolder = field<s32>(playerSensor->mParentActor, 0xA4);
    return vcall<bool>(modelHolder, 0xC);
}
