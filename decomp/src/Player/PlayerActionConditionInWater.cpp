#include "Player/PlayerActionConditionInWater.hpp"

#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerProperty.hpp"

bool PlayerActionConditionInWater::isMet()
{
    PlayerAreaChecker* areaChecker = mAreaChecker;
    return areaChecker->isInWater(mProperty->mPosition);
}

PlayerActionConditionInWater::PlayerActionConditionInWater(PlayerProperty* property, PlayerAreaChecker* areaChecker)
{
    mProperty = property;
    mAreaChecker = areaChecker;
}
