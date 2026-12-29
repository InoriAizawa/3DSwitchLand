#include "Library/Nerve/KeyMoveMapPartsNrvMoveSign.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveMapParts.hpp"

const char* KeyMoveMapPartsNrvMoveSign::getActionName()
{
    return "MoveSign";
}

void KeyMoveMapPartsNrvMoveSign::execute(al::NerveKeeper* a1)
{
    KeyMoveMapParts* host = (KeyMoveMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "MiddleKeySign");
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Move");
}
