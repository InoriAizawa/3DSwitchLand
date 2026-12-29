#include "Library/Thread/InitializeThread.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/ThreadDelegate.hpp"
#include "Library/Sead/ThreadState.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 data_003B2B14;
extern f32 data_003B2B18;
extern u8 data_003DAB98[];

bool al::InitializeThread::tryWaitDone()
{
    s32 v;
    if (mIsDone) {
        v = 1;
    } else {
        sead::DelegateThread* thread = mThread;
        ThreadState state = thread->mState;
        if (state != cThreadState_Terminated && state != cThreadState_Released) {
            v = 0;
        } else {
            thread->destroy();
            v = 1;
            mIsDone = v;
        }
    }
    return v;
}

void al::InitializeThread::start()
{
    sead::DelegateThread* thread = mThread;
    thread->start();
    mIsDone = false;
}

al::InitializeThread::InitializeThread(const sead::SafeString& name, const al::FunctorBase& functor, sead::Heap* heap, s32 priority, s32 stackSize)
{
    mThread = NULL;
    mHeap = heap;
    mFunctor = NULL;
    mIsDone = false;
    void* p = operator new(0x88);
    void* thread = p;
    if (thread) {
        void* delegate = operator new(16);
        if (delegate) {
            f32 x9 = data_003B2B14;
            f32 x10 = data_003B2B18;
            field<s32>(delegate, 0x4) = (s32)this;
            field<f32>(delegate, 0x8) = x9;
            field<f32>(delegate, 0xC) = x10;
            field<s32>(delegate, 0x0) = (s32)data_003DAB98;
        }
        new (thread) sead::DelegateThread(name, (sead::ThreadDelegate*)delegate, mHeap, priority, 1, 0x7FFFFFFF, stackSize, 32);
        p = thread;
    }
    mThread = (sead::DelegateThread*)p;
    mFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
}

void SeRepeater::update(al::IUseAudioKeeper* user, const char* seName)
{
    if (mStep == mFirstStep) al::startSeByName(user, seName);
    s32 firstStep = mFirstStep;
    s32 interval = mInterval;
    s32 v2 = mStep + 1;
    mStep = v2;
    if (interval + firstStep <= v2) mStep = firstStep;
}

SeRepeater::SeRepeater(s32 firstStep, s32 interval)
{
    mFirstStep = firstStep;
    mInterval = interval;
    mStep = 0;
}
