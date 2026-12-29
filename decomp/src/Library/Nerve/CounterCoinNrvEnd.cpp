#include "Library/Nerve/CounterCoinNrvEnd.hpp"

#include "Layout/CounterCoin.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CounterCoinNrvEnd::execute(al::NerveKeeper* a1)
{
    CounterCoin* host = (CounterCoin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
}
