#include "Library/Nerve/WalkerStateChaseNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void WalkerStateChaseNrvEnd::execute(al::NerveKeeper* a1)
{
    WalkerStateChase* host = (WalkerStateChase*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        const char* p = host->mChaseParam->mEndActionName.cstr();
        al::tryStartAction(host->mActor, p);
    }
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isGreaterStep((al::IUseNerve*)host, host->mChaseParam->mEndTime)) return;
    host->kill();
}
