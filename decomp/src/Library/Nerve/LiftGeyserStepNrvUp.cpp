#include "Library/Nerve/LiftGeyserStepNrvUp.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LiftGeyserStep.hpp"

const char* LiftGeyserStepNrvUp::getActionName()
{
    return "Up";
}

void LiftGeyserStepNrvUp::execute(al::NerveKeeper* a1)
{
    LiftGeyserStep* host = (LiftGeyserStep*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host->mGeyserModel, "Hit");
        al::tryStartActionIfExist(host, "Up");
        host->mVelocityY = 0.0f;
    }
    host->mCurrentHeight = al::calcNerveSmoothValue(host, host->mUpStep, 0.0f, host->mHeight);
    if (!al::isGreaterStep(host, host->mKeepStep + host->mUpStep)) return;
    al::startNerveAction(host, "Fall");
}
