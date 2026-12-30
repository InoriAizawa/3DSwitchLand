#include "Library/Thread/FunctorBase.hpp"

#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/ThreadDelegate.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003A2F64;
extern s32 data_003A2F68;
extern u8 data_003DABA4[];

void al::AsyncFunctorThread::threadFunction()
{
    al::FunctorBase* functor = mFunctor;
    vcall<void>(functor, 0x0);
    mIsDone = true;
}

al::AsyncFunctorThread::~AsyncFunctorThread()
{
    sead::DelegateThread* thread = mThread;
    thread->quitAndDestroySingleThread(false);
}

al::AsyncFunctorThread::AsyncFunctorThread(const sead::SafeString& name, const al::FunctorBase& functor, s32 priority)
{
    mThread = NULL;
    mFunctor = NULL;
    mIsDone = true;
    void* p = operator new(0x88);
    void* p2 = p;
    if (p2) {
        void* p3 = operator new(16);
        if (p3) {
            s32 v3 = data_003A2F68;
            field<s32>(p3, 0x8) = data_003A2F64;
            field<s32>(p3, 0xC) = v3;
            field<s32>(p3, 0x0) = (s32)data_003DABA4;
            field<s32>(p3, 0x4) = (s32)this;
        }
        new (p2) sead::DelegateThread(name, (sead::ThreadDelegate*)p3, NULL, priority, 0, 0x7FFFFFFF, 0x1000, 4);
        p = p2;
    }
    mThread = (sead::DelegateThread*)p;
    mFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
    sead::DelegateThread* thread = mThread;
    thread->start();
}
