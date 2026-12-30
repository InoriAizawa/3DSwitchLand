#include "Library/Nerve/SwitchSlideMapPartsNrvMoveSign.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"

const char* SwitchSlideMapPartsNrvMoveSign::getActionName()
{
    return "MoveSign";
}

void SwitchSlideMapPartsNrvMoveSign::execute(al::NerveKeeper* nerveKeeper)
{
    SwitchSlideMapParts* host = (SwitchSlideMapParts*)nerveKeeper->mHost;
    if ((!al::isFirstStep(host) || al::tryStartActionIfExist(host, "MoveSign")) && !al::isActionEnd(host)) return;
    al::startNerveAction(host, "Move");
}
