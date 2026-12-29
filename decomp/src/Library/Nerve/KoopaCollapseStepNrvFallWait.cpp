#include "Library/Nerve/KoopaCollapseStepNrvFallWait.hpp"

#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KoopaCollapseStep.hpp"

const char* KoopaCollapseStepNrvFallWait::getActionName()
{
    return "FallWait";
}

void KoopaCollapseStepNrvFallWait::execute(al::NerveKeeper* nerveKeeper)
{
    KoopaCollapseStep* host = (KoopaCollapseStep*)nerveKeeper->mHost;
    if (!al::isGreaterEqualStep(host, host->mDelayFrame)) return;
    al::startNerveAction(host, "Fall");
}
