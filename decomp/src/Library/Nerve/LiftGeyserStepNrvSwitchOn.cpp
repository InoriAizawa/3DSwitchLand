#include "Library/Nerve/LiftGeyserStepNrvSwitchOn.hpp"

#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LiftGeyserStep.hpp"

const char* LiftGeyserStepNrvSwitchOn::getActionName()
{
    return "SwitchOn";
}

void LiftGeyserStepNrvSwitchOn::execute(al::NerveKeeper* a1)
{
    LiftGeyserStep* host = (LiftGeyserStep*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mSwitchOnDelayStep)) return;
    al::startNerveAction(host, "Sign");
}
