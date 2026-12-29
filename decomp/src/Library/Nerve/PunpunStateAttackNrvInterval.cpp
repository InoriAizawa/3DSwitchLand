#include "Library/Nerve/PunpunStateAttackNrvInterval.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowSign.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateAttackNrvInterval::execute(al::NerveKeeper* a1)
{
    PunpunStateAttack* host = (PunpunStateAttack*)a1->mHost;
    bool isFirstStep = al::isFirstStep((al::IUseNerve*)host);
    if (isFirstStep) al::tryStartAction(host->mPunpun, host->mThrowNum <= 1 ? "Wait" : "ThrowWait");
    bool isIntervalEnd = al::isGreaterEqualStep((al::IUseNerve*)host, *host->mParam->mBoomerangInterval);
    if (!isIntervalEnd) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvThrowSign);
}
