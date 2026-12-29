#include "Player/PlayerUpperPunchStart.hpp"

#include "Enemy/HitSensor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void rp::startPlayerUpperPunchTimer(al::HitSensor* playerSensor, s32 frameNum)
{
    s32 upperPunchTimer = field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xD0);
    vcall<void>(upperPunchTimer, 0x0, frameNum);
}
