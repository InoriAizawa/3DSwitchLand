#include "Library/Nerve/KeyMoveMapPartsNrvStopSign.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KeyMoveMapParts.hpp"

const char* KeyMoveMapPartsNrvStopSign::getActionName()
{
    return "StopSign";
}

void KeyMoveMapPartsNrvStopSign::execute(al::NerveKeeper* a1)
{
    KeyMoveMapParts* host = (KeyMoveMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "StopSign");
    if (!al::isActionEnd(host)) return;
    al::tryStartActionIfExist(host, "Stop");
}
