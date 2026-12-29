#include "Player/PlayerActionConditionRaccoonDogSpecial.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerFigure.hpp"

bool PlayerActionConditionRaccoonDogSpecial::isMet()
{
    return mFigureStatus->mFigure == cPlayerFigure_RaccoonDogSpecial ? 1 : 0;
}

PlayerActionConditionRaccoonDogSpecial::PlayerActionConditionRaccoonDogSpecial(PlayerFigureStatus* figureStatus)
{
    mFigureStatus = figureStatus;
}
