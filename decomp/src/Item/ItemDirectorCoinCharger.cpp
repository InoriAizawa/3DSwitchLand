#include "Item/CoinCharger.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/ButtonBack.hpp"
#include "System/Heap.hpp"

void ItemDirector::initCoinCharger(const al::LayoutInitInfo& info)
{
    mCoinCharger = new CoinCharger(info);
}
