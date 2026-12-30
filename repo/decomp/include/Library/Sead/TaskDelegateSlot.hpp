#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class TaskDelegateSlot; }

// What a sead::AssertEvent or a task's constructor tells something to: a delegate, kept in mDelegateBuffer, and its place in the event's list.
// 0x3c bytes, as far as is known
class sead::TaskDelegateSlot : public sead::IDisposer
{
public:
    ~TaskDelegateSlot(); // 0039A854

    sead::ListNode mListNode; // 10
    sead::TaskDelegateSlot* mListData; // 18
    sead::ListImpl* mList; // 1C
    void* mDelegate; // 20
    s32 mDelegateBuffer[5]; // 24
    bool mIsConnected; // 38
    u8 unk39[0x3];
};
