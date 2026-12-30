#include "Library/Nerve/WalkerStateFindNrvJumpStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void WalkerStateFindNrvJumpStart::execute(al::NerveKeeper* a1)
{
    WalkerStateFind* host = (WalkerStateFind*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::addVelocityAgainstGravity(host->mActor, host->mFindParam->mJumpPower);
        al::tryStartAction(host->mActor, "JumpStart");
    }
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isActionEnd(host->mActor)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateFindNrvJumpLoop);
}
