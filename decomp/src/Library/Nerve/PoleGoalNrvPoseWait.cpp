#include "Library/Nerve/PoleGoalNrvPoseWait.hpp"

#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/PoleGoal.hpp"
#include "MapObj/PoleGoalType.hpp"

void PoleGoalNrvPoseWait::execute(al::NerveKeeper* a1)
{
    PoleGoal* host = (PoleGoal*)a1->mHost;
    PoleGoalType poseType = host->mType;
    bool v = al::isStep(host, poseType == cPoleGoalType_Super ? 0x58 : (poseType == cPoleGoalType_Last ? 0x11B : 1));
    if (v) host->mIsShowClear = true;
    bool v3 = rp::isPuppetActionEnd(host->mPlayerPuppet);
    if (v3) host->mIsDemoEnd = true;
}
