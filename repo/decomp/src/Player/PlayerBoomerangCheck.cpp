#include "Player/PlayerBoomerangCheck.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerInput.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerBoomerang(al::HitSensor* playerSensor)
{
    return field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x0) == 4 ? 1 : 0;
}

bool rp::isPlayerPropellerGlide(al::HitSensor* playerSensor)
{
    s32 v = field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xD8);
    return vcall<bool>(v, 0x8);
}

bool rp::isPuppetJumpTriggered(PlayerBindPuppet* puppet)
{
    PlayerInput* input = puppet->getInput();
    return input->isJumpTriggeredRecently();
}
