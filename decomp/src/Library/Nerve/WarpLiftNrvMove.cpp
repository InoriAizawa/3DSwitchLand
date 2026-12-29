#include "Library/Nerve/WarpLiftNrvMove.hpp"

#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/WarpLift.hpp"
#include "Types.hpp"

const char* WarpLiftNrvMove::getActionName()
{
    return "Move";
}

void WarpLiftNrvMove::execute(al::NerveKeeper* a1)
{
    WarpLift* host = (WarpLift*)a1->mHost;
    s32 v = host->unk74 + 1;
    host->unk74 = v;
    s32 v2 = v % host->mPointNum;
    host->unk74 = v2;
    al::setTrans(host, host->mPointTranses[v2]);
    al::setQuat(host, host->mPointQuats[host->unk74]);
    al::resetPosition(host);
    al::startHitReaction(host, "\203\217\201\133\203\166" /* ワープ */);
    al::startNerveAction(host, "Wait");
}
