#include "Library/Nerve/ClockMapPartsNrvRotate.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/ClockMapParts.hpp"
#include "Types.hpp"

const char* ClockMapPartsNrvRotate::getActionName()
{
    return "Rotate";
}

void ClockMapPartsNrvRotate::execute(al::NerveKeeper* a1)
{
    ClockMapParts* host = (ClockMapParts*)a1->mHost;
    f32 rate = al::calcNerveRate(host, host->mRotateTime);
    f32 degree = al::modf((rate + (f32)host->mRotateCount) * host->mClockAngleDegree + 360.0f, 360.0f);
    al::setQuatRotatedLocalAxisDegree(host, host->mStartQuat, host->mRotateAxis, degree);
    if (!al::isGreaterEqualStep(host, host->mRotateTime)) return;
    host->mRotateCount++;
    al::startNerveAction(host, "Wait");
}
