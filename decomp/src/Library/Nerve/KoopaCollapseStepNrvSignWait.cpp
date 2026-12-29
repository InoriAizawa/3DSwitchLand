#include "Library/Nerve/KoopaCollapseStepNrvSignWait.hpp"

#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KoopaCollapseStep.hpp"

const char* KoopaCollapseStepNrvSignWait::getActionName()
{
    return "SignWait";
}

void KoopaCollapseStepNrvSignWait::execute(al::NerveKeeper* nerveKeeper)
{
    KoopaCollapseStep* host = (KoopaCollapseStep*)nerveKeeper->mHost;
    if (!al::isGreaterEqualStep(host, host->mDelayFrame)) return;
    al::startNerveAction(host, "Sign");
}
