#include "Library/Nerve/PunpunStateAttackNrvThrowEnd.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateAttackNrvInterval.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateAttackNrvThrowEnd::execute(al::NerveKeeper* a1)
{
    PunpunStateAttack* host = (PunpunStateAttack*)a1->mHost;
    bool isFirstStep = al::isFirstStep((al::IUseNerve*)host);
    if (isFirstStep) al::tryStartAction(host->mPunpun, host->mThrowNum <= 1 ? "ThrowEnd" : "ThrowEndSecond");
    bool isActionEnd = al::isActionEnd(host->mPunpun);
    if (!isActionEnd) return;
    if (host->mBoomerangNum > host->mThrowNum) {
        al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvInterval);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvThrowWait);
}
