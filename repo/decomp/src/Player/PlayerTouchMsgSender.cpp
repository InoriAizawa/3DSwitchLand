#include "Player/PlayerTouchMsgSender.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerSuperStar.hpp"
#include "Types.hpp"

bool PlayerTouchMsgSender::send(PlayerCollisionMsgSender* sender)
{
    PlayerSuperStar* superStar = mSuperStar;
    s32 v = 0;
    if (superStar->isActive() || mFigureStatus->mFigure == cPlayerFigure_RaccoonDogWhite) {
        s32 v4 = sender->sendToGroundParts(4);
        s32 v6 = v4 | sender->sendToCeilingParts(4);
        s32 v8 = v6 | sender->sendToFrontWallParts(4);
        s32 v10 = v8 | sender->sendToBackWall(4);
        s32 v12 = v10 | sender->sendToRightWall(4);
        v = v12 | sender->sendToLeftWall(4);
    }
    s32 v15 = v | sender->sendToGroundParts(3);
    s32 v17 = v15 | sender->sendToCeilingParts(3);
    s32 v19 = v17 | sender->sendToFrontWallParts(3);
    s32 v21 = v19 | sender->sendToBackWall(3);
    s32 v23 = v21 | sender->sendToRightWall(3);
    return sender->sendToLeftWall(3) | v23;
}

PlayerTouchMsgSender::PlayerTouchMsgSender(PlayerSuperStar* superStar, PlayerFigureStatus* figureStatus)
{
    mSuperStar = superStar;
    mFigureStatus = figureStatus;
}
