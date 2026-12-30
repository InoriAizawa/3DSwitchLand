#include "Item/IUseItemGathering.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemGathering.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/ItemGatheringNrvComplete.hpp"
#include "Library/Nerve/ItemGatheringNrvFail.hpp"
#include "Library/Nerve/ItemGatheringNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void ItemGathering::onComplete()
{

}

void ItemGathering::onGetItem()
{

}

// Fails when all items have disappeared.
void ItemGathering::checkFail()
{
    void** ptrs = mItems.mPtrs;
    for (;;) {
        if (ptrs == &mItems.mPtrs[mItems.mPtrNum]) return;
        void* ptrs2 = *ptrs;
        if (vcall<s32>(ptrs2, 0x4) != 0) break;
        ptrs = &ptrs[1];
    }
    onFail();
    al::setNerve(this, &sItemGatheringNrvFail);
}

void ItemGathering::checkComplete()
{
    void** ptrs = mItems.mPtrs;
    for (;;) {
        if (ptrs == &mItems.mPtrs[mItems.mPtrNum]) {
            onComplete();
            al::setNerve(this, &sItemGatheringNrvComplete);
            return;
        }
        void* ptrs2 = *ptrs;
        if (vcall<s32>(ptrs2, 0x0) == 0) break;
        ptrs = &ptrs[1];
    }
    onGetItem();
}

void ItemGathering::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sItemGatheringNrvWait, 0);
    s32 v5 = al::calcLinkChildNum(info);
    if (v5 <= 0) return;
    mItems.setBuffer(v5, operator new[](v5 << 2));
    s32 i = 0;
    do {
        IUseItemGathering* iUseItemGathering = createItem(info, i);
        s32 ptrNum = mItems.mPtrNum;
        if (ptrNum < mItems.mPtrNumMax) {
            mItems.mPtrs[ptrNum] = iUseItemGathering;
            mItems.mPtrNum++;
        }
        i++;
    } while (i < v5);
    makeActorDead();
}

void ItemGathering::onFail()
{

}

ItemGathering::ItemGathering(const char* name)
    : al::MapObjActor(name)
{
    mItems.mPtrNum = 0;
    mItems.mPtrNumMax = 0;
    mItems.mPtrs = NULL;
}

void ItemGatheringNrvWait::execute(al::NerveKeeper* a1)
{

}
