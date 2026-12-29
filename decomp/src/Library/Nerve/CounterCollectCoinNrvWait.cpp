#include "Library/Nerve/CounterCollectCoinNrvWait.hpp"

#include "Layout/CounterCollectCoin.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CounterCollectCoinNrvWait::execute(al::NerveKeeper* a1)
{
    CounterCollectCoin* host = (CounterCollectCoin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}
