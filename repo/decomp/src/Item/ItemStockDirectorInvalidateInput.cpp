#include "Item/ItemStockDirector.hpp"
#include "Layout/ButtonItemStock.hpp"

void ItemStockDirector::invalidateInput()
{
    mButton->mIsValidInput = false;
}
