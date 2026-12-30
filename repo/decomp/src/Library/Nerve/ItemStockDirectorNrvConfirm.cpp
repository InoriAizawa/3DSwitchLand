#include "Library/Nerve/ItemStockDirectorNrvConfirm.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Layout/ButtonItemStockParts.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonItemStockNrvWait.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStartWarp.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/ItemStockDirectorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void ButtonItemStock::cancelUse()
{
    ButtonBase* buttonBase = rp::getButton(mButtonGroup, 0);
    buttonBase->release();
    al::setNerve((al::LiveActor*)this, &sButtonItemStockNrvWait);
}

void ItemStockDirectorNrvConfirm::execute(al::NerveKeeper* a1)
{
    ItemStockDirector* host = (ItemStockDirector*)a1->mHost;
    if (!host->mConfirmWindow) {
        host->mConfirmWindow = rp::startSystemConfirm("PatapataWingConfirm");
        host->mWipeUpper->startClose(-1);
    }
    if (host->mConfirmWindow->isDecided()) {
        al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvStartWarp);
        return;
    }
    if (!host->mConfirmWindow->isCanceled()) return;
    host->mButton->cancelUse();
    host->mWipeUpper->startOpen(-1);
    host->mConfirmWindow = NULL;
    al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvWait);
}
