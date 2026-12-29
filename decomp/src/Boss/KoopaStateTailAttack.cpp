#include "Boss/KoopaStateTailAttack.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateTailAttackNrvAttack.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PlayerParts.hpp"

void KoopaStateTailAttack::kill()
{
    al::invalidateHitSensor(mKoopa, "Tail");
    mIsDead = true;
}

void KoopaStateTailAttack::appear()
{
    al::setNerve((al::LiveActor*)this, &sKoopaStateTailAttackNrvAttack);
    mIsDead = false;
}

KoopaStateTailAttack::KoopaStateTailAttack(Koopa* koopa)
{
    mKoopa = koopa;
    initNerve(&sKoopaStateTailAttackNrvAttack, 0);
}

void KoopaStateTailAttackNrvAttack::execute(al::NerveKeeper* a1)
{
    KoopaStateTailAttack* host = (KoopaStateTailAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mKoopa, "TailAttack");
        return;
    }
    if (al::isStep((al::IUseNerve*)host, 0x1A)) al::validateHitSensor(host->mKoopa, "Tail");
    if (al::isLessStep((al::IUseNerve*)host, 0x46) || (!al::isActionEnd(host->mKoopa) && !host->mKoopa->isPlayerOnSwitchSide())) return;
    host->kill();
}
