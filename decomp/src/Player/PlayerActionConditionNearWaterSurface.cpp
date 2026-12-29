#include "Player/PlayerActionConditionNearWaterSurface.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerActionConditionNearWaterSurface::isMet()
{
    PlayerConst* playerConst;
    s32 getHeightFunc;
    PlayerWaterHeightChecker* waterHeightChecker = mWaterHeightChecker;
    bool isNear = waterHeightChecker->isFoundSurface();
    if (isNear) {
        PlayerWaterHeightChecker* waterHeightChecker2 = mWaterHeightChecker;
        if (waterHeightChecker2->getHeight() > 0.0f) {
            PlayerWaterHeightChecker* waterHeightChecker3 = mWaterHeightChecker;
            f32 waterHeight = waterHeightChecker3->getHeight();
            if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
                playerConst = rp::getPlayerConst();
                getHeightFunc = field<s32>(field<s32>(playerConst, 0x0), 0x3B0);
            } else {
                playerConst = rp::getPlayerConst();
                getHeightFunc = field<s32>(field<s32>(playerConst, 0x0), 0x3A8);
            }
            if (waterHeight < ((f32 (*)(s32))getHeightFunc)((s32)playerConst)) {
                isNear = true;
                return isNear;
            }
        }
        isNear = false;
    }
    return isNear;
}

PlayerActionConditionNearWaterSurface::PlayerActionConditionNearWaterSurface(PlayerWaterHeightChecker* waterHeightChecker, PlayerFigureStatus* figureStatus)
{
    mWaterHeightChecker = waterHeightChecker;
    mFigureStatus = figureStatus;
}
