#include "Library/Nerve/CounterTimeLimitNrvCountEnd.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"
#include "Library/Nerve/CounterTimeLimitNrvTimeUp.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CounterTimeLimitNrvCountEnd::execute(al::NerveKeeper* a1)
{
    CounterTimeLimit* host = (CounterTimeLimit*)a1->mHost;
    if (rp::getStageTimeLeft() > 0) {
        host->mTimeUpWaitStep = 0x14;
        al::setNerve((al::LiveActor*)host, &sCounterTimeLimitNrvCount);
        return;
    }
    s32 timeUpWaitStep = host->mTimeUpWaitStep;
    if (timeUpWaitStep > 0) {
        host->mTimeUpWaitStep = timeUpWaitStep - 1;
        return;
    }
    al::setNerve((al::LiveActor*)host, &sCounterTimeLimitNrvTimeUp);
}
