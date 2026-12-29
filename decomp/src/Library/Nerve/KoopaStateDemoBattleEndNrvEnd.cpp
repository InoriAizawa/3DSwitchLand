#include "Library/Nerve/KoopaStateDemoBattleEndNrvEnd.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBattleEnd.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void KoopaStateDemoBattleEndNrvEnd::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleEnd* host = (KoopaStateDemoBattleEnd*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::setVelocity(host->mKoopa, sead::Vector3f::zero);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0)) return;
    host->kill();
}
