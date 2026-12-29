#include "Library/Nerve/BlockDragonNrvDown.hpp"

#include "Enemy/BlockDragon.hpp"
#include "Enemy/BlockDragonHead.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BlockDragonNrvDown::execute(al::NerveKeeper* a1)
{
    BlockDragon* host = (BlockDragon*)a1->mHost;
    if (!host->mHead->mFlags.mIsDead) return;
    host->kill();
}
