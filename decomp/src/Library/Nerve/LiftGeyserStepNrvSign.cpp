#include "Library/Nerve/LiftGeyserStepNrvSign.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LiftGeyserStep.hpp"

const char* LiftGeyserStepNrvSign::getActionName()
{
    return "Sign";
}

void LiftGeyserStepNrvSign::execute(al::NerveKeeper* a1)
{
    LiftGeyserStep* host = (LiftGeyserStep*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host->mGeyserModel, "EmitSign");
        al::tryStartActionIfExist(host, "Sign");
    }
    if (!al::isGreaterEqualStep(host, 0xF)) return;
    al::startNerveAction(host, "Up");
}
