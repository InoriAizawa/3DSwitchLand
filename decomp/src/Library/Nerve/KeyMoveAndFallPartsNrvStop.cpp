#include "Library/Nerve/KeyMoveAndFallPartsNrvStop.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"

const char* KeyMoveAndFallPartsNrvStop::getActionName()
{
    return "Stop";
}

void KeyMoveAndFallPartsNrvStop::execute(al::NerveKeeper* nerveKeeper)
{
    KeyMoveAndFallParts* host = (KeyMoveAndFallParts*)nerveKeeper->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "StopSign");
}
