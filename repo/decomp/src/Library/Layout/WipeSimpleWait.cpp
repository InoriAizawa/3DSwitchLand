#include "Library/Layout/WipeSimpleWait.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/CounterCoinEnd.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Layout/WipeSimpleNrvWaitTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterCoinNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void deleteArray(void* memory)
{
    if (!memory) return;
    sead::Heap* heap = sHeapMgr->findContainHeap(memory);
    if (!heap) return;
    vcall<void>(heap, 0x18, (s32)memory);
}

void al::WipeSimple::startWait()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sWipeSimpleNrvWait);
}

bool rp::isWipeClosed()
{
    return rp::getCommonLayoutHolder()->mWhiteFadeUpper->isCloseEnd();
}

bool al::WipeSimple::isCloseEnd()
{
    return al::isNerve((al::LiveActor*)this, &sWipeSimpleNrvWait);
}

void CounterCoin::end()
{
    al::setNerve((al::LiveActor*)this, &sCounterCoinNrvEnd);
}
