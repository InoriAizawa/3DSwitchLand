#include "Layout/CounterCoinStartAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoin.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinNrvAppear.hpp"
#include "Library/Nerve/NerveTypes.hpp"

void CounterCoin::startAppear()
{
    al::setNerve((al::LiveActor*)this, &sCounterCoinNrvAppear);
}
