#include "Library/Nerve/KoopaStateReappearNrvTailAttack.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateReappear.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void KoopaStateReappearNrvTailAttack::execute(al::NerveKeeper* a1)
{
    KoopaStateReappear* host = (KoopaStateReappear*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "TailAttack");
    if (!al::isActionEnd(host->mKoopa)) return;
    al::tryStartAction(host->mKoopa, "Wait");
    host->kill();
}
