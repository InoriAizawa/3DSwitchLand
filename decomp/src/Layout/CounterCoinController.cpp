#include "Layout/CounterCoinController.hpp"

#include "Layout/CounterCoin.hpp"
#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"
#include "Library/Nerve/CounterCoinControllerNrvShow.hpp"
#include "Library/Nerve/NerveTypes.hpp"

CounterCoinController::CounterCoinController(CounterCoin* counterCoin)
{
    mCounterCoin = counterCoin;
    initNerve(&sCounterCoinControllerNrvShow, 0);
}
