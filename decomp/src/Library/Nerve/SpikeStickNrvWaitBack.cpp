#include "Library/Nerve/SpikeStickNrvWaitBack.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SpikeStick.hpp"
#include "Types.hpp"

const char* SpikeStickNrvWaitBack::getActionName()
{
    return "WaitBack";
}

void SpikeStickNrvWaitBack::execute(al::NerveKeeper* a1)
{
    SpikeStick* host = (SpikeStick*)a1->mHost;
    al::isFirstStep(host);
    s32 v3 = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
    if (v3 < 0) v3 = 0x3C;
    if (!al::isGreaterEqualStep(host, v3 - 0x19)) return;
    al::startNerveAction(host, "MoveSign");
}
