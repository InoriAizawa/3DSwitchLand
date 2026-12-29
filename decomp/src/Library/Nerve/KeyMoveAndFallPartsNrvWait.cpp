#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::tryGetArg5(bool* arg, const al::ByamlIter& iter)
{
    return al::tryGetArgBool(arg, iter, "Arg5");
}

const char* KeyMoveAndFallPartsNrvWait::vf08()
{
    return "Wait";
}

void KeyMoveAndFallPartsNrvWait::execute(al::NerveKeeper* a1)
{
    s32 b18[3];
    KeyMoveAndFallParts* host = (KeyMoveAndFallParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 v2 = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
        if (v2 >= 0) host->mWaitTime = v2;
    }
    if (al::isGreaterEqualStep(host, host->mWaitTime)) {
        field<u8>(b18, 0x0) = 0;
        al::tryGetArg4((bool*)b18, *al::getNextKeyPlacementInfo(host->mKeyPoseKeeper));
        if (field<u8>(b18, 0x0) == 0 || !al::tryStartActionIfExist(host, "MoveSign")) {
            field<u8>(b18, 0x4) = 0;
            al::tryGetArg5((bool*)((s32)b18 + 4), *al::getNextKeyPlacementInfo(host->mKeyPoseKeeper));
            if (field<u8>(b18, 0x4) == 0) {
                al::startNerveAction(host, "Move");
                return;
            }
            if (!al::tryStartActionIfExist(host, "FallSign")) {
                al::startNerveAction(host, "Fall");
                return;
            }
            al::startNerveAction(host, "FallSign");
            return;
        }
        al::startNerveAction(host, "MoveSign");
    }
}
