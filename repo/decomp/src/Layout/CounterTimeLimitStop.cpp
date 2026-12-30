#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"

void CounterTimeLimit::stop()
{
    if (al::isNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop)) return;
    al::setNerve((al::LiveActor*)this, &sCounterTimeLimitNrvStop);
}
