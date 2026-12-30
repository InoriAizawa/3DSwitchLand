#include "Player/PlayerPropellerBlockRemove.hpp"

#include "Enemy/HitSensor.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void rp::removePropellerBlock(al::HitSensor* playerSensor, bool isAtGoal, bool isBlowLow)
{
    s32 wearKind;
    s32 modelHolder = field<s32>(playerSensor->mParentActor, 0xA4);
    vcall<void>(modelHolder, 0x20);
    wearKind = 0;
    ((PlayerWearBox*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xAC))->remove(wearKind, isAtGoal, isBlowLow);
}
