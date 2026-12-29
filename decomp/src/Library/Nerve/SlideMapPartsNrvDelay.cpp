#include "Library/Nerve/SlideMapPartsNrvDelay.hpp"

#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SlideMapParts.hpp"

const char* SlideMapPartsNrvDelay::getActionName()
{
    return "Delay";
}

void SlideMapPartsNrvDelay::execute(al::NerveKeeper* a1)
{
    SlideMapParts* host = (SlideMapParts*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mDelayTime)) return;
    al::startNerveAction(host, "Wait");
}
