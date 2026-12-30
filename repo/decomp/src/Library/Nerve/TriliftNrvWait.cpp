#include "Library/Nerve/TriliftNrvWait.hpp"

#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Trilift.hpp"

const char* TriliftNrvWait::getActionName()
{
    return "Wait";
}

void TriliftNrvWait::execute(al::NerveKeeper* a1)
{
    Trilift* host = (Trilift*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mWaitTime)) return;
    al::startHitReactionStart(host);
    al::startNerveAction(host, "Rotate");
}
