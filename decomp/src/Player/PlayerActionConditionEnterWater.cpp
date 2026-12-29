#include "Player/PlayerActionConditionEnterWater.hpp"

#include "Player/PlayerAreaChecker.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

bool PlayerActionConditionEnterWater::isMet()
{
    s32 isOut;
    PlayerAreaChecker* areaChecker = mAreaChecker;
    PlayerProperty* property = mProperty;
    if (mIsOutOfWater) return areaChecker->isInWater(property->mPosition);
    if (!areaChecker->isInWater(property->mPosition)) {
        isOut = 1;
    } else {
        isOut = 0;
    }
    mIsOutOfWater = isOut;
    return false;
}

void PlayerActionConditionEnterWater::setup()
{
    mIsOutOfWater = false;
}

PlayerActionConditionEnterWater::PlayerActionConditionEnterWater(PlayerProperty* property, PlayerAreaChecker* areaChecker)
{
    mIsOutOfWater = false;
    mProperty = property;
    mAreaChecker = areaChecker;
}
