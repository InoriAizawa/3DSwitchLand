#include "Library/Nerve/ClockMapPartsNrvRotateSign.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/ClockMapParts.hpp"

const char* ClockMapPartsNrvRotateSign::getActionName()
{
    return "RotateSign";
}

void ClockMapPartsNrvRotateSign::execute(al::NerveKeeper* a1)
{
    ClockMapParts* host = (ClockMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "MiddleSign");
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Rotate");
}
