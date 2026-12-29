#include "Library/Layout/LayoutPaneGroup.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Types.hpp"

void al::showPaneGroup(al::LayoutActor* layout, const char* groupName)
{
    layout->mLayoutKeeper->findPaneGroup(groupName)->show();
}

void al::tryOffStageSwitchB(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734() && stageSwitchAccesser->isOnSwitch()) stageSwitchAccesser->offSwitch();
}
