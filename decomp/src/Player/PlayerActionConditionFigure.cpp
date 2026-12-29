#include "Player/PlayerActionConditionFigure.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerFigure.hpp"

PlayerActionConditionFigure::PlayerActionConditionFigure(PlayerFigureStatus* figureStatus, const PlayerFigure& figure)
{
    mFigureStatus = figureStatus;
    mFigure = figure;
}

bool PlayerActionConditionFigure::isMet()
{
    return mFigureStatus->mFigure == mFigure ? 1 : 0;
}
