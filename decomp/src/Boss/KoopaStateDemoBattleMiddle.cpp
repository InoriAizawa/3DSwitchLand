#include "Boss/KoopaStateDemoBattleMiddle.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateDemoBattleMiddleNrvRoar.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void KoopaStateDemoBattleMiddle::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBattleMiddleNrvRoar);
}

KoopaStateDemoBattleMiddle::KoopaStateDemoBattleMiddle(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateDemoBattleMiddleNrvRoar, 0);
}

void KoopaStateDemoBattleMiddleNrvRoar::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleMiddle* host = (KoopaStateDemoBattleMiddle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "Roar");
    if (!al::isActionEnd(host->mKoopa)) return;
    al::tryStartAction(host->mKoopa, "Wait");
    host->kill();
}
