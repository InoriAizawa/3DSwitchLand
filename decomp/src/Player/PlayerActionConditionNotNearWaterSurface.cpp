#include "Player/PlayerActionConditionNotNearWaterSurface.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerActionConditionNotNearWaterSurface::isMet()
{
    PlayerConst* playerConst;
    s32 getHeightFunc;
    s32 isNotNear;
    PlayerWaterHeightChecker* waterHeightChecker = mWaterHeightChecker;
    if (waterHeightChecker->isFoundSurface()) {
        PlayerWaterHeightChecker* waterHeightChecker2 = mWaterHeightChecker;
        f32 waterHeight = waterHeightChecker2->getHeight();
        if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
            playerConst = rp::getPlayerConst();
            getHeightFunc = field<s32>(field<s32>(playerConst, 0x0), 0x3B4);
        } else {
            playerConst = rp::getPlayerConst();
            getHeightFunc = field<s32>(field<s32>(playerConst, 0x0), 0x3AC);
        }
        if (!(waterHeight >= ((f32 (*)(s32))getHeightFunc)((s32)playerConst))) {
            PlayerWaterHeightChecker* waterHeightChecker3 = mWaterHeightChecker;
            if (!(waterHeightChecker3->getHeight() <= 0.0f)) {
                isNotNear = 0;
                return isNotNear;
            }
        }
    }
    isNotNear = 1;
    return isNotNear;
}

PlayerActionConditionNotNearWaterSurface::PlayerActionConditionNotNearWaterSurface(PlayerWaterHeightChecker* waterHeightChecker, PlayerFigureStatus* figureStatus)
{
    mWaterHeightChecker = waterHeightChecker;
    mFigureStatus = figureStatus;
}
