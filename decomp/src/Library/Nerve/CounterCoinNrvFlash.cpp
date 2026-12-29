#include "Library/Nerve/CounterCoinNrvFlash.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinParts.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/CoinNum.hpp"
#include "Types.hpp"

void CounterCoinNrvFlash::execute(al::NerveKeeper* a1)
{
    CounterCoin* host = (CounterCoin*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) {
        s32 coinNum = rp::getCoinNum();
        setCoinNumText(host, "TxtCoin", coinNum >= 0x64 ? 0x63 : coinNum);
        al::startLayoutAnim(host, "Flash");
    }
    bool v9 = al::isLayoutAnimEnd(host);
    if (!v9) return;
    al::setNerve((al::LiveActor*)host, &sCounterCoinNrvWait);
}
