#include "Library/Nerve/BlockStateItemNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemType.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateItem.hpp"

void BlockStateItemNrvEnd::execute(al::NerveKeeper* a1)
{
    BlockStateItem* host = (BlockStateItem*)a1->mHost;
    if ((host->mItemType != cItemType_Propeller || !al::isStep((al::IUseNerve*)host, 2)) && !al::isActionEnd(host->mActor)) return;
    host->appearEmptyBlock();
}
