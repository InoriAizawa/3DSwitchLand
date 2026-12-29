#include "Library/Nerve/BlockStateItemNrvCoinRandom10.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateItem.hpp"

void BlockStateItemNrvCoinRandom10::execute(al::NerveKeeper* a1)
{
    BlockStateItem* host = (BlockStateItem*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->appearEmptyBlock();
}
