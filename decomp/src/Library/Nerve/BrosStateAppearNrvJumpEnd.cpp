#include "Library/Nerve/BrosStateAppearNrvJumpEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BrosStateAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BrosStateAppearNrvJumpEnd::execute(al::NerveKeeper* a1)
{
    BrosStateAppear* host = (BrosStateAppear*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mActor, "JumpEnd");
        al::tryStartAction(host->mWeapon, "JumpEnd");
    }
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}
