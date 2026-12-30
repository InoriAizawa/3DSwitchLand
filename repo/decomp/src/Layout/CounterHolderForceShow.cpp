#include "Layout/CounterHolderForceShow.hpp"

#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinController.hpp"
#include "Layout/CounterHolder.hpp"
#include "Scene/SceneUpdate.hpp"

bool rp::forceShowCounterCoin()
{
    CounterHolder* counterHolder = rp::getCounterHolder();
    if (counterHolder->mIsNoCounterCoin) return false;
    counterHolder->mCounterCoinController->forceShow();
    return true;
}

void CounterHolder::killCounterCoin()
{
    CounterCoin* counterCoin = mCounterCoin;
    counterCoin->kill();
}
