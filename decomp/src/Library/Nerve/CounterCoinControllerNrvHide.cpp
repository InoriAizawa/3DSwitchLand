#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"

#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinControllerNrvCount.hpp"
#include "Library/Nerve/CounterCoinControllerNrvShow.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CounterCoinControllerNrvHide::execute(al::NerveKeeper* a1)
{
    CounterCoinController* host = (CounterCoinController*)a1->mHost;
    if (host->mCounterCoin->isFlash()) {
        al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvCount);
        return;
    }
    if (!rp::isPlayerIdle()) {
        al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvHide);
        return;
    }
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x14)) return;
    host->mCounterCoin->startAppear();
    al::setNerve((al::LiveActor*)host, &sCounterCoinControllerNrvShow);
}
