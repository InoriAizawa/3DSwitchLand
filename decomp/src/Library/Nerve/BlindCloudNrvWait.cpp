#include "Library/Nerve/BlindCloudNrvWait.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BlindCloud.hpp"
#include "Types.hpp"

const char* BlindCloudNrvWait::getActionName()
{
    return "Wait";
}

void BlindCloudNrvWait::execute(al::NerveKeeper* a1)
{
    BlindCloud* host = (BlindCloud*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 v2 = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
        if (v2 >= 0) host->mWaitTime = v2;
    }
    if (!al::isGreaterEqualStep(host, host->mWaitTime)) return;
    al::startNerveAction(host, "Move");
}
