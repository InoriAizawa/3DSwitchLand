#include "Library/Nerve/SlideMapPartsNrvWait.hpp"

#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SlideMapParts.hpp"

const char* SlideMapPartsNrvWait::getActionName()
{
    return "Wait";
}

void SlideMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    SlideMapParts* host = (SlideMapParts*)a1->mHost;
    if (!al::isGreaterStep(host, host->mWaitTime)) return;
    al::startNerveAction(host, "Move");
}
