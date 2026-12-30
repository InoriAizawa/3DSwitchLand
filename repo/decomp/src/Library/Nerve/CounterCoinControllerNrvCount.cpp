#include "Library/Nerve/CounterCoinControllerNrvCount.hpp"

#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CounterCoinControllerNrvCount::execute(al::NerveKeeper* a1)
{
    CounterCoinController* host = (CounterCoinController*)a1->mHost;
    if (host->mCounterCoin->isFlash()) {
        al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvCount);
        return;
    }
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x78) || rp::isPlayerIdle()) return;
    host->mCounterCoin->end();
    al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvHide);
}
