#include "MapObj/BlockBrickItem.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockBrickItemNrvBlockItem.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BlockBrickItem::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return mStateBlockItem->receiveMsg(msg, other, self);
}

void BlockBrickItem::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BlockBrick", NULL);
    al::initNerve(this, &sBlockBrickItemNrvBlockItem, 1);
    BlockStateItem* p = new BlockStateItem(this, info, "BlockBrick", true, false);
    mStateBlockItem = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sBlockBrickItemNrvBlockItem, "BlockItem");
    mStateBlockItem->mIsHitByRolling = true;
    makeActorAppeared();
}

BlockBrickItem::BlockBrickItem(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlockItem = NULL;
}

void BlockBrickItemNrvBlockItem::execute(al::NerveKeeper* a1)
{
    BlockBrickItem* host = (BlockBrickItem*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    host->kill();
}
