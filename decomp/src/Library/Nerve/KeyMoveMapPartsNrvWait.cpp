#include "Library/Nerve/KeyMoveMapPartsNrvWait.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveMapParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

const char* KeyMoveMapPartsNrvWait::getActionName()
{
    return "Wait";
}

void KeyMoveMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    s32 b10[1];
    KeyMoveMapParts* host = (KeyMoveMapParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 v2 = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
        if (v2 >= 0) host->mWaitTime = v2;
    }
    if (al::isGreaterEqualStep(host, host->mWaitTime)) {
        field<u8>(b10, 0x0) = 0;
        al::tryGetArg4((bool*)b10, *al::getNextKeyPlacementInfo(host->mKeyPoseKeeper));
        if (field<u8>(b10, 0x0) == 0 || !al::isExistAction(host, "MiddleKeySign")) {
            al::startNerveAction(host, "Move");
            return;
        }
        al::startNerveAction(host, "MoveSign");
    }
}
