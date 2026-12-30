#include "Layout/PaneCollectCoin.hpp"

#include "Item/ItemDirectorGet.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHeadPos.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Save/CourseState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::calcPlayerMiddleLayoutPos(sead::Vector2f* layoutPos)
{
    sead::Vector3f middlePosWork;
    sead::Vector3f posSum;
    sead::Vector3f middlePos;
    sead::Vector3f headPos;
    sead::Vector3f posSumWork;
    rp::getPlayerHeadPos(&headPos);
    posSumWork.setAdd(rp::getPlayerPos(), headPos);
    posSum = posSumWork;
    middlePosWork.setMul(posSum, 0.5f);
    middlePos = middlePosWork;
    al::calcLayoutPosFromWorldPos(layoutPos, middlePos);
}

bool rp::isPlayerFigureRaccoonDogSpecial()
{
    s32 isSpecial;
    if (rp::getPlayerFigure() == 5) {
        isSpecial = 1;
    } else {
        isSpecial = 0;
    }
    return isSpecial;
}

void rp::setPaneCollectCoin(al::LayoutActor* layout, const char* paneName, s32 serialIndex)
{
    sead::WFormatFixedSafeString<4> text(L"");
    for (s32 i = 0; i < 3; i++) {
        sead::WFormatFixedSafeString<2> wFormatFixedSafeString(L"%c", rp::getCollectCoinIconChar(rp::isGetCollectCoin(serialIndex, i)));
        copyStringAt(&text, i, wFormatFixedSafeString, -1);
    }
    al::setPaneString(layout, sead::SafeString(paneName), text.cstr(), 0);
}
