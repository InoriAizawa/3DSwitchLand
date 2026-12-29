#include "Library/Nerve/KeyMoveMapPartsNrvActivate.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveMapParts.hpp"

const char* KeyMoveMapPartsNrvActivate::getActionName()
{
    return "Activate";
}

void KeyMoveMapPartsNrvActivate::execute(al::NerveKeeper* a1)
{
    KeyMoveMapParts* host = (KeyMoveMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "MoveSign");
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Move");
}
