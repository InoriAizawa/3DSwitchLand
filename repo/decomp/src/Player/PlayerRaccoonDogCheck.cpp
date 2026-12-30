#include "Player/PlayerRaccoonDogCheck.hpp"

#include "Enemy/HitSensor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerRaccoonDog(al::HitSensor* playerSensor)
{
    return field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x0) == 3 ? 1 : 0;
}
