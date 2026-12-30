#include "Player/PlayerActionConditionNoWaterSurface.hpp"

#include "Player/PlayerWaterHeightChecker.hpp"

bool PlayerActionConditionNoWaterSurface::isMet()
{
    PlayerWaterHeightChecker* waterHeightChecker = mWaterHeightChecker;
    return waterHeightChecker->isFoundSurface() ^ 1;
}

PlayerActionConditionNoWaterSurface::PlayerActionConditionNoWaterSurface(PlayerWaterHeightChecker* waterHeightChecker)
{
    mWaterHeightChecker = waterHeightChecker;
}
