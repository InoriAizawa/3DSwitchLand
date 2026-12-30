#include "Library/Switch/StageSwitchDeadOn.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Types.hpp"

void al::onSwitchDeadOn(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_DeadOn);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) al::onStageSwitch(stageSwitchAccesser3);
}

bool al::isOnSwitchDeadOn(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_DeadOn);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) return stageSwitchAccesser3->FUN_0024e734();
    return false;
}
