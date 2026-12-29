#include "Library/Nerve/KeyMoveAndFallPartsNrvFallSign.hpp"

#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"

const char* KeyMoveAndFallPartsNrvFallSign::getActionName()
{
    return "FallSign";
}

void KeyMoveAndFallPartsNrvFallSign::execute(al::NerveKeeper* nerveKeeper)
{
    KeyMoveAndFallParts* host = (KeyMoveAndFallParts*)nerveKeeper->mHost;
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Fall");
}
