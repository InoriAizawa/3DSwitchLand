#include "Library/Sead/ThreadDelegate.hpp"

#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/Thread.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::DelegateThread::~DelegateThread()
{

}

sead::DelegateThread::DelegateThread(const sead::SafeString& name, sead::ThreadDelegate* delegate, sead::Heap* heap, s32 priority, s32 blockType, s32 quitMessage, s32 stackSize, s32 messageQueueSize)
    : sead::Thread(name, heap, priority, blockType, quitMessage, stackSize, messageQueueSize)
{
    mDelegate = delegate;
}

void sead::DelegateThread::calc_(s32 message)
{
    sead::ThreadDelegate* delegate = mDelegate;
    vcall<void>(delegate, 0x0, (s32)this, message, (s32)this);
}
