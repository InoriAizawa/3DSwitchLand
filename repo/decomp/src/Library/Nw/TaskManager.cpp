#include "Library/Crt/Printf.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nn::os::BlockingQueue::finalize()
{
    mLock.mLockCount = -1;
}

nw::snd::internal::Task* nw::snd::internal::TaskManager::getNextTask(s32 priority, bool isRemoved)
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    nw::ut::internal::LinkListImpl* taskList = &mLists[priority];
    if ((s32)taskList->mCount == 0) {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        return NULL;
    }
    nw::ut::internal::LinkListNode* taskLink = taskList->mNode.mNext;
    if (isRemoved) taskList->eraseNode(taskLink);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return (nw::snd::internal::Task*)((u8*)taskLink + -0x4);
}
