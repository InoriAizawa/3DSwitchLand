#include "Library/Stage/StageSwitchTryOn.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Types.hpp"

void Koopa::onMovePointStageSwitch()
{
    al::tryOnStageSwitchA(mMovePointKeeper->getCurrentPoint());
}

void al::tryOnStageSwitchA(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* accesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        accesser = NULL;
    } else {
        al::StageSwitchAccesser* foundAccesser = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        accesser = foundAccesser;
        if (!accesser) return;
        foundAccesser->isTypeKillDeadOn();
    }
    if (accesser && accesser->FUN_0024e734() && !accesser->isOnSwitch()) al::onStageSwitch(accesser);
}

bool rp::isPuppetActionEnd(PlayerBindPuppet* puppet)
{
    return puppet->isActionEnd();
}

void rp::movePuppetOnGround(PlayerBindPuppet* puppet)
{
    PlayerCollision* collision = puppet->getCollision();
    collision->moveOnGround();
}
