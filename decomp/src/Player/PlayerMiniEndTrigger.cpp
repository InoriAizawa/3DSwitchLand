#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerMiniEndTrigger.hpp"

PlayerMiniEndTrigger::PlayerMiniEndTrigger(PlayerFigureStatus* figureStatus)
{
    mFigureStatus = figureStatus;
    mFigure = cPlayerFigure_Super;
    mIsMiniEnd = false;
}

bool PlayerMiniEndTrigger::isMiniEnd()
{
    return mIsMiniEnd;
}
