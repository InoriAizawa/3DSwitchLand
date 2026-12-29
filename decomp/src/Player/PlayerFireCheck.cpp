#include "Player/PlayerFireCheck.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool rp::isPlayerFire(al::HitSensor* playerSensor)
{
    return field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x0) == 2 ? 1 : 0;
}
