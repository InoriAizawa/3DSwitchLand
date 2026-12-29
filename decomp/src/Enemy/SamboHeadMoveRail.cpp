#include "Enemy/SamboHeadMoveRail.hpp"

#include "Enemy/Kameck.hpp"
#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboHead.hpp"
#include "Enemy/SamboHeadParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SamboHeadNrvBrake.hpp"
#include "Library/Nerve/SamboHeadNrvMoveRail.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void SamboHeadNrvMoveRail::execute(al::NerveKeeper* a1)
{
    sead::Vector3f* headTrans;
    SamboHead* host = (SamboHead*)a1->mHost;
    if (al::isFirstStep(host)) al::emitEffect(&((al::IUseEffectKeeper&)*host), "Move", NULL);
    s32 i = 0;
    if (host->mBodyNum > 0) {
        while (host->mBodies[i]->isBlowDownOrDead()) {
            i++;
            if (host->mBodyNum <= i) goto L1A;
        }
        if (i != -1) {
            sead::Vector3f* bodyTrans = &al::getTrans(host->mBodies[i]);
            host->mMoveEffectTrans.x = bodyTrans->x;
            host->mMoveEffectTrans.y = bodyTrans->y;
            host->mMoveEffectTrans.z = bodyTrans->z;
            goto L30;
        }
    }
L1A:;
    headTrans = &al::getTrans(host);
    host->mMoveEffectTrans.x = headTrans->x;
    host->mMoveEffectTrans.y = headTrans->y;
    host->mMoveEffectTrans.z = headTrans->z;
L30:;
    if (!al::isLessEqualStep(host, 0xF)) {
        al::moveSyncRail(host, host->mMoveSpeed);
    } else {
        s32 step = al::getNerveStep(host);
        al::moveSyncRail(host, (f32)step * 0.06666667f * host->mMoveSpeed);
    }
    f32 edgeDistance = al::calcRailCoordToEdge(host);
    if (!(edgeDistance < host->mMoveSpeed * 8.0f)) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvSamboMove", 2);
        return;
    }
    al::setNerve(host, &sSamboHeadNrvBrake);
}

void SamboHeadNrvMoveRail::executeOnEnd(al::NerveKeeper* a1)
{
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*((SamboHead*)a1->mHost)), "Move");
}

void SamboHeadNrvTurnWait::execute(al::NerveKeeper* a1)
{
    SamboHead* host = (SamboHead*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mTurnWaitTime)) return;
    al::reverseRail(host);
    al::setNerve(host, &sSamboHeadNrvMoveRail);
}
