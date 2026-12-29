#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCountEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/GameDataFlag.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void rp::advanceStageTime(s32 step)
{
    PlaySession* playSession = getPlaySession();
    s32 elapsedTime = playSession->mElapsedTime;
    if (elapsedTime >= 0) playSession->mElapsedTime = elapsedTime + step;
    s32 timeLeft = playSession->mTimeLeft - step;
    if (timeLeft < 0) {
        timeLeft = 0;
    } else if (0x55DA < timeLeft) {
        timeLeft = 0x55DA;
    }
    playSession->mTimeLeft = timeLeft;
}

void CounterTimeLimitNrvCount::execute(al::NerveKeeper* a1)
{
    CounterTimeLimit* host = (CounterTimeLimit*)a1->mHost;
    rp::advanceStageTime(host->mTimeStep);
    host->updateTimeText();
    if (rp::getStageTimeLeft() > 0) return;
    al::setNerve((al::LiveActor*)host, &sCounterTimeLimitNrvCountEnd);
}
