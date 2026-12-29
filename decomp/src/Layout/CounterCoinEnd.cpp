#include "Layout/CounterCoinEnd.hpp"

#include "Item/CoinCharger.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/CounterCoin.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CoinChargerNrvEnd.hpp"
#include "Library/Nerve/CounterCoinNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"

bool CoinCharger::isEnd()
{
    return al::isNerve((al::LiveActor*)this, &sCoinChargerNrvEnd);
}

bool CounterCoin::isEnd()
{
    return al::isNerve((al::LiveActor*)this, &sCounterCoinNrvEnd);
}
