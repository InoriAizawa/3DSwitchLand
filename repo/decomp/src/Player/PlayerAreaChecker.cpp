#include "Item/CoinChargerStart.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerAttackMsg.hpp"

PlayerAreaChecker::PlayerAreaChecker()
{

}

bool PlayerAreaChecker::isInDeathArea(const sead::Vector3f& position)
{
    return al::isInDeathArea(position);
}

bool PlayerAreaChecker::isInWater(const sead::Vector3f& position)
{
    return al::isInWater(position);
}

bool PlayerAreaChecker::isInWaterFall(const sead::Vector3f& position)
{
    return al::isInAreaObj("WaterFallArea", position);
}
