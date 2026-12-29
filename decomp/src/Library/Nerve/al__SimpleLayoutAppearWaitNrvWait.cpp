#include "Library/Nerve/al__SimpleLayoutAppearWaitNrvWait.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::InitializeThread::threadFunc(sead::Thread* thread, s32 message)
{
    s32 v;
    sead::Heap* heap = mHeap;
    if (!heap) {
        v = 1;
    } else {
        v = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    al::FunctorBase* functor = mFunctor;
    vcall<void>(functor, 0x0);
    sead::DelegateThread* thread2 = mThread;
    thread2->quit(false);
    sead::Heap* heap2 = (sead::Heap*)v;
    if (v == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void al::SimpleLayoutAppearWaitNrvWait::execute(al::NerveKeeper* a1)
{
    al::SimpleLayoutAppearWait* host = (al::SimpleLayoutAppearWait*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}
