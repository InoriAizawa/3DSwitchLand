#include "Library/Nerve/GoAndReturnPartsNrvActivate.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/GoAndReturnParts.hpp"

const char* GoAndReturnPartsNrvActivate::getActionName()
{
    return "Activate";
}

void GoAndReturnPartsNrvActivate::execute(al::NerveKeeper* nerveKeeper)
{
    GoAndReturnParts* host = (GoAndReturnParts*)nerveKeeper->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "Activate");
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Go");
}
