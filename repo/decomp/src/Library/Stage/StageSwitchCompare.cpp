#include "Library/Stage/StageSwitchCompare.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Types.hpp"

bool al::isSameStageSwitchA(al::IUseStageSwitch* userA, al::IUseStageSwitch* userB)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchAccesser* stageSwitchAccesser4;
    al::StageSwitchKeeper* stageSwitchKeeper = userA->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) {
        al::StageSwitchKeeper* stageSwitchKeeper7 = userB->getStageSwitchKeeper();
        if (!stageSwitchKeeper7) {
            stageSwitchAccesser4 = NULL;
        } else {
            al::StageSwitchAccesser* stageSwitchAccesser5 = stageSwitchKeeper7->getStageSwitchAccesser(cStageSwitchKind_A);
            stageSwitchAccesser4 = stageSwitchAccesser5;
            if (!stageSwitchAccesser4) return false;
            stageSwitchAccesser5->isTypeKillDeadOn();
        }
        al::StageSwitchAccesser* stageSwitchAccesser6 = stageSwitchAccesser4;
        if (stageSwitchAccesser6) return stageSwitchAccesser3->isSameSwitch(stageSwitchAccesser6);
    }
    return false;
}
