#include "Library/Nerve/CounterCoinControllerNrvShow.hpp"

#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinControllerNrvCount.hpp"
#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CounterCoinControllerNrvShow::execute(al::NerveKeeper* a1)
{
    CounterCoinController* host = (CounterCoinController*)a1->mHost;
    if (host->mCounterCoin->isFlash()) {
        al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvCount);
        return;
    }
    if (rp::isPlayerIdle()) return;
    host->mCounterCoin->end();
    al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvHide);
}
