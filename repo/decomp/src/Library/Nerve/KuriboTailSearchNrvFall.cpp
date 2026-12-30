#include "Library/Nerve/KuriboTailSearchNrvFall.hpp"

#include "Enemy/KuriboTailSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KuriboTailSearchNrvLand.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void KuriboTailSearchNrvFall::execute(al::NerveKeeper* a1)
{
    KuriboTailSearch* host = (KuriboTailSearch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "JumpWait");
    host->updateVelocity();
    al::scaleVelocity(host, 0.95f);
    if (!al::isOnGround(host, 0)) return;
    al::validateClipping(host);
    al::setNerve(host, &sKuriboTailSearchNrvLand);
}
