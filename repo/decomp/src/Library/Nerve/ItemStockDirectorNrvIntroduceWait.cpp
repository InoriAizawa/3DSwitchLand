#include "Library/Nerve/ItemStockDirectorNrvIntroduceWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ItemStockDirectorNrvIntroduce.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"

void ItemStockDirectorNrvIntroduceWait::execute(al::NerveKeeper* a1)
{
    ItemStockDirector* host = (ItemStockDirector*)a1->mHost;
    if (!al::isStep((al::IUseNerve*)host, 0xC)) return;
    al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvIntroduce);
}
