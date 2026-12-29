#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinControllerNrvForceHide.hpp"
#include "Library/Nerve/CounterCoinControllerNrvForceShow.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"

void CounterCoinController::forceShow()
{
    if (al::isNerve((al::LiveActor*)this, &sCounterCoinControllerNrvForceHide)) return;
    if (mCounterCoin->isEnd()) mCounterCoin->startAppear();
    al::setNerve((al::LiveActor*)this, &sCounterCoinControllerNrvForceShow);
}
