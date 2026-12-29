#include "Library/Nw/TaskManagerExecute.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Takes a waiting task out of its list; if it is already running, waits until it is done.
void nw::snd::internal::TaskManager::cancelTask(nw::snd::internal::Task* task)
{
    if (tryRemoveTask(task)) return;
    task->mFinishedEvent.wait();
}

bool nw::snd::internal::TaskManager::tryRemoveTask(nw::snd::internal::Task* task)
{
    s32 scopedLock[1];
    nw::ut::internal::LinkListNode* node;
    nw::ut::internal::LinkListNode* next;
    s32 lock;
    s32 lockCount;
    s32 lockValue;
    s32 isFailed;
    s32 v13;
    s32 v14;
    nw::ut::internal::LinkListImpl* list;
    new (scopedLock) nn::os::ScopedLock(&mLock);
    s32 i = 0;
L7:;
    for (;;) {
        list = &mLists[(u8)i];
        next = list->mNode.mNext;
        do {
            s32 isEnd = next != &list->mNode ? 0 : 1;
            node = next;
            if ((isEnd ^ 1) == 0) {
                i++;
                if ((u32)i < 3) goto L7;
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
                return false;
            }
            next = node->mNext;
        } while ((u32)(s32)((u8*)node + -0x4) != (u32)(s32)task);
        list->eraseNode(node);
        field<u8>(node, 0xC) = 4;
        ((nn::os::LightEvent*)((u8*)node + 0x8))->signal();
        lock = field<s32>(scopedLock, 0x0);
        lockCount = field<s32>(lock, 0x8) - 1;
        field<s32>(lock, 0x8) = lockCount;
        if (lockCount == 0) {
        L22:;
            field<s32>(lock, 0x4) = 0;
            do {
                lockValue = ldrex(lock);
                isFailed = strex(-lockValue, lock);
            } while (isFailed != 0);
            if (-lockValue > 1) v13 = svc<0x22, 0x3f>(v14, sAddressArbiter, lock, 0, 1, (s32)node, (s32)task);
        }
        return true;
    }
    list->eraseNode(node);
    field<u8>(node, 0xC) = 4;
    ((nn::os::LightEvent*)((u8*)node + 0x8))->signal();
    lock = field<s32>(scopedLock, 0x0);
    lockCount = field<s32>(lock, 0x8) - 1;
    field<s32>(lock, 0x8) = lockCount;
    if (lockCount == 0) goto L22;
    return true;
}

void nw::snd::internal::TaskManager::executeTasks()
{
    s32 scopedLock[1];
    nw::snd::internal::Task* task;
    for (;;) {
        new (scopedLock) nn::os::ScopedLock(&mLock);
        nw::snd::internal::Task* nextTask = getNextTask(2, true);
        if (!nextTask) {
            nextTask = getNextTask(1, true);
            if (!nextTask) {
                nextTask = getNextTask(0, true);
                if (!nextTask) {
                    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
                    task = NULL;
                    goto L25;
                }
            }
        }
        task = nextTask;
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
    L25:;
        if (!task) break;
        mCurrentTask = task;
        task->execute();
        task->mState = 3;
        task->mFinishedEvent.signal();
        mCurrentTask = NULL;
    }
}
