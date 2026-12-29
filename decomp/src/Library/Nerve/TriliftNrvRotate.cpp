#include "Library/Nerve/TriliftNrvRotate.hpp"

#include "Enemy/PooSpanner.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Trilift.hpp"
#include "Types.hpp"

const char* TriliftNrvRotate::getActionName()
{
    return "Rotate";
}

void TriliftNrvRotate::execute(al::NerveKeeper* a1)
{
    Trilift* host = (Trilift*)a1->mHost;
    f32 rate = al::calcNerveRate(host, host->mRotateTime);
    f32 degree = al::modf((rate + (f32)host->mRotateCount) * host->mRotateDegree + 360.0f, 360.0f);
    al::setQuatRotatedLocalAxisDegree(host, host->mInitQuat, host->mRotateAxis, degree);
    host->mStepRotateZ = -degree;
    if (!al::isGreaterEqualStep(host, host->mRotateTime)) return;
    host->mRotateCount++;
    al::startHitReactionEnd(host);
    al::startNerveAction(host, "Wait");
}
