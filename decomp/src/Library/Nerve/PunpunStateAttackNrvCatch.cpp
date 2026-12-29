#include "Library/Nerve/PunpunStateAttackNrvCatch.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerWanderAreaTarget.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowEnd.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowSign.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void PunpunStateAttackNrvCatch::execute(al::NerveKeeper* a1)
{
    PunpunStateAttack* host = (PunpunStateAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mPunpun, "Catch");
        PunpunBoomerang* caughtBoomerang = host->mCaughtBoomerang;
        if (caughtBoomerang) {
            al::tryStartAction(caughtBoomerang, "Catch");
            al::tryStartAction(al::getShadow(host->mCaughtBoomerang, "Body"), "Catch");
        }
    }
    if (!al::isActionEnd(host->mPunpun)) return;
    PunpunBoomerang* boomerang = host->mCaughtBoomerang;
    if (boomerang) {
        boomerang->kill();
        host->mCaughtBoomerang = NULL;
    }
    if (host->mBoomerangNum > host->mThrowNum) {
        al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvThrowSign);
        return;
    }
    if (!rp::isAnyBoomerangAlive(host->mBoomerangs)) {
        host->kill();
        return;
    }
    al::setNerve((al::LiveActor*)host, &sPunpunStateAttackNrvThrowWait);
}
