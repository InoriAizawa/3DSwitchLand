#include "Library/Nerve/BeatBlockNrvDisappear.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BeatBlockNrvHide.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BeatBlock.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void BeatBlockNrvDisappear::execute(al::NerveKeeper* a1)
{
    BeatBlock* host = (BeatBlock*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReactionDisappear(host);
        if (!host->mIsExistDisappearAction) goto L1C;
        al::tryStartAction(host, "Disappear");
    }
    if (host->mIsExistDisappearAction) {
        if (!al::isActionEnd(host)) return;
        al::setNerve(host, &sBeatBlockNrvHide);
        al::invalidateCollisionParts(host);
        return;
    }
L1C:;
    if (al::isGreaterStep(host, 5)) {
        al::setNerve(host, &sBeatBlockNrvHide);
        al::invalidateCollisionParts(host);
        host->kill();
    }
}
