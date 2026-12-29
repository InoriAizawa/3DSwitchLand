#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerFigureBlinker.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Types.hpp"

PlayerFigureBlinker::PlayerFigureBlinker(PlayerFigureStatus* figureStatus, PlayerModelHolder* modelHolder)
{
    mFigureStatus = figureStatus;
    mModelHolder = modelHolder;
    mShownFigure = figureStatus->mFigure;
    PlayerFigure shownFigure = mShownFigure;
    mBlinkFrame = 0;
    mFigure = shownFigure;
}

bool PlayerFigureBlinker::isBlink()
{
    s32 blinkFrame = mBlinkFrame;
    if (blinkFrame != 0) blinkFrame = 1;
    return blinkFrame;
}
