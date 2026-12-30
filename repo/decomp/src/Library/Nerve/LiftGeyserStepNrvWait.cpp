#include "Library/Nerve/LiftGeyserStepNrvWait.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LiftGeyserStep.hpp"

const char* LiftGeyserStepNrvWait::getActionName()
{
    return "Wait";
}

void LiftGeyserStepNrvWait::execute(al::NerveKeeper* a1)
{
    LiftGeyserStep* host = (LiftGeyserStep*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host->mGeyserModel, "Wait");
        al::tryStartActionIfExist(host, "Wait");
        al::invalidateDrawClipping(host);
    }
    if (!al::isGreaterStep(host, host->mWaitStep)) return;
    al::startNerveAction(host, "Sign");
}
