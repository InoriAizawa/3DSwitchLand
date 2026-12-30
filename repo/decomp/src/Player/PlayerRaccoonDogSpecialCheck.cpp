#include "Player/PlayerRaccoonDogSpecialCheck.hpp"

#include "Enemy/HitSensor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerRaccoonDogSpecial(al::HitSensor* playerSensor)
{
    return field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x0) == 5 ? 1 : 0;
}
