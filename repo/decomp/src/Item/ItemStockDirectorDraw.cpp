#include "Item/ItemStockDirectorDraw.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Library/LiveActor/ActorModelMtx.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonItemStockNrvGet.hpp"
#include "Library/Nerve/ButtonItemStockNrvGetWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileStarNum.hpp"

void ItemStockDirector::drawBottom(sead::Matrix34f* viewMtx)
{
    al::LiveActor* currentItemModel = mButton->mCurrentItemModel;
    if (!currentItemModel) return;
    al::setModelMtx(currentItemModel, viewMtx);
}

void ButtonItemStock::startGet(StockItem item)
{
    al::LiveActor* currentItemModel = mCurrentItemModel;
    if (currentItemModel) currentItemModel->makeActorDead();
    mCurrentItemModel = mItemModels[item - 1];
    ButtonBase* buttonBase = rp::getButton(mButtonGroup, 0);
    buttonBase->enable();
    al::setNerve((al::LiveActor*)this, &sButtonItemStockNrvGet);
}

void ButtonItemStock::startGetWait()
{
    al::setNerve((al::LiveActor*)this, &sButtonItemStockNrvGetWait);
}

void ItemStockDirector::validateInput()
{
    mButton->mIsValidInput = true;
}
