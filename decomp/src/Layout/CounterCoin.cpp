#include "Layout/CounterCoinParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinStartAppear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinNrvAppear.hpp"
#include "Library/Nerve/CounterCoinNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/CoinNum.hpp"
#include "Types.hpp"

void CounterCoin::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCounterCoinNrvAppear);
}

CounterCoin::CounterCoin(al::LayoutInitInfo* a1)
    : al::LayoutActor("\203\122\203\103\203\223\203\112\203\105\203\223\203\136" /* コインカウンタ */)
{
    initNerve(&sCounterCoinNrvWait, 0);
    al::initLayoutActor(this, *a1, "CounterCoin", NULL);
    s32 v6 = rp::getCoinNum();
    setCoinNumText(this, "TxtCoin", v6 >= 0x64 ? 0x63 : v6);
}

void CounterCoinNrvWait::execute(al::NerveKeeper* a1)
{
    CounterCoin* host = (CounterCoin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}

void CounterCoinNrvAppear::execute(al::NerveKeeper* a1)
{
    CounterCoin* host = (CounterCoin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterCoinNrvWait);
}
