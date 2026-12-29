#include "Item/ItemAppear.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinControllerNrvForceHide.hpp"
#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"
#include "Library/Nerve/CounterCoinControllerNrvShow.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"

void CounterCoinController::endForceShow()
{
    if (al::isNerve((al::LiveActor*)this, &sCounterCoinControllerNrvForceHide)) return;
    al::setNerve((al::LiveActor*)this, &sCounterCoinControllerNrvShow);
}
