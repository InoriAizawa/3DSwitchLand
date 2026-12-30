#include "Player/PlayerActionConditionInDeathArea.hpp"

#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerProperty.hpp"

bool PlayerActionConditionInDeathArea::isMet()
{
    PlayerAreaChecker* areaChecker = mAreaChecker;
    return areaChecker->isInDeathArea(mProperty->mPosition);
}

PlayerActionConditionInDeathArea::PlayerActionConditionInDeathArea(PlayerProperty* property, PlayerAreaChecker* areaChecker)
{
    mProperty = property;
    mAreaChecker = areaChecker;
}
