#include "Library/Nerve/SwitchSlideMapPartsNrvStopSign.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"

const char* SwitchSlideMapPartsNrvStopSign::getActionName()
{
    return "StopSign";
}

void SwitchSlideMapPartsNrvStopSign::execute(al::NerveKeeper* nerveKeeper)
{
    SwitchSlideMapParts* host = (SwitchSlideMapParts*)nerveKeeper->mHost;
    if ((!al::isFirstStep(host) || al::tryStartActionIfExist(host, "StopSign")) && !al::isActionEnd(host)) return;
    al::startNerveAction(host, "Stop");
}
