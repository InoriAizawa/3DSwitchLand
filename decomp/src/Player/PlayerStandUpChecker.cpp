#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSphereMoveChecker.hpp"
#include "Player/PlayerStandUpChecker.hpp"

PlayerStandUpChecker::PlayerStandUpChecker(PlayerSphereMoveChecker* spaceChecker, PlayerProperty* property, PlayerFigureStatus* figureStatus)
{
    mIsExistSpace = false;
    mSpaceChecker = spaceChecker;
    mProperty = property;
    mFigureStatus = figureStatus;
}

bool PlayerStandUpChecker::isEnableStandUp()
{
    return mFigureStatus->mFigure != cPlayerFigure_Mini ? mIsExistSpace : 1;
}
