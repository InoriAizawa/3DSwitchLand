#include "Library/Nerve/KeyMoveAndFallPartsNrvActivate.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"

const char* KeyMoveAndFallPartsNrvActivate::getActionName()
{
    return "Activate";
}

void KeyMoveAndFallPartsNrvActivate::execute(al::NerveKeeper* nerveKeeper)
{
    KeyMoveAndFallParts* host = (KeyMoveAndFallParts*)nerveKeeper->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "MoveSign");
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Wait");
}
