#include "MapObj/BlockQuestion.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockQuestionNrvBlockItem.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void BlockQuestion::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BlockQuestion", NULL);
    al::initNerve(this, &sBlockQuestionNrvBlockItem, 1);
    BlockStateItem* p = new BlockStateItem(this, info, "BlockQuestion", true, false);
    mStateBlockItem = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sBlockQuestionNrvBlockItem, "BlockItem");
    mStateBlockItem->mIsHitByRolling = true;
    makeActorAppeared();
}

BlockQuestion::BlockQuestion(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlockItem = NULL;
}

bool BlockQuestion::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return mStateBlockItem->receiveMsg(msg, other, self);
}

void BlockQuestionNrvBlockItem::execute(al::NerveKeeper* a1)
{
    BlockQuestion* host = (BlockQuestion*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    host->kill();
}
