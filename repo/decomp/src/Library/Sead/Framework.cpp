#include "Library/Sead/Framework.hpp"

#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgr.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void sead::initializeFramework(const sead::FrameworkInitializeArg& arg)
{
    sead::Arena* arena = arg.mArena;
    if (!arena) {
        ((sead::HeapMgr*)arg.mHeapSize)->initialize((s32)arena);
    } else {
        sead::Arena::initialize(arena);
    }
    s32* r0 = &sRootHeapNum;
    s32 rootHeapNum = *r0;
    if (rootHeapNum != 0) r0 = (s32*)r0[2];
    s32 rootHeap = rootHeapNum != 0 ? *r0 : 0;
    sead::Heap* threadHeap = create(0, "sead::ThreadMgr", (sead::Heap*)rootHeap, 1, false);
    sead::ThreadMgr::createInstance(threadHeap);
    sThreadMgr->initialize(threadHeap);
    vcall<void>(threadHeap, 0x10);
    sead::GlobalRandom::createInstance((sead::Heap*)rootHeap);
}
