#include "Library/Nerve/BlockStateItemNrvKill.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateItem.hpp"

void BlockStateItemNrvKill::execute(al::NerveKeeper* a1)
{
    BlockStateItem* host = (BlockStateItem*)a1->mHost;
    host->kill();
}
