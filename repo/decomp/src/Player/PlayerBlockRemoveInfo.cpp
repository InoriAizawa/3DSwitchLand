#include "Player/PlayerBlockRemoveInfo.hpp"

#include "Enemy/HitSensor.hpp"
#include "Player/PlayerWearBoxTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

PlayerBlockRemoveInfo* rp::getPlayerBlockRemoveInfo(al::HitSensor* playerSensor)
{
    return (PlayerBlockRemoveInfo*)field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xAC), 0x14);
}
