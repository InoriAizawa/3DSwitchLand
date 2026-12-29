#include "Library/Sead/ThreadMgrParts.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Sead/MessageQueue.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::ThreadMgr::ThreadMgr()
{
    mList.mStartEnd.mNext = &mList.mStartEnd;
    mList.mCount = 0;
    mList.mStartEnd.mPrev = &mList.mStartEnd;
    mMainThread = NULL;
}

nn::os::ThreadLocalStorage::ThreadLocalStorage()
{
    s32 i = 0;
    u16 sTlsSlotUsedBits2 = sTlsSlotUsedBits;
    while ((lsr(sTlsSlotUsedBits2, i) & 1) != 0) {
        i++;
        if (i >= 16) {
            i = -1;
            break;
        }
    }
    if ((u32)i < 16) sTlsSlotUsedBits = sTlsSlotUsedBits2 | lsl(1, i);
    mSlot = i;
    if (i < 0) nn::err::handleFailedResult((s32)(s32)0xD8601838);
}

nn::os::ThreadLocalStorage::~ThreadLocalStorage()
{
    s32 slot = mSlot;
    u16 sTlsSlotUsedBits2 = sTlsSlotUsedBits;
    if ((lsr(sTlsSlotUsedBits2, slot) & 1) != 0) sTlsSlotUsedBits = sTlsSlotUsedBits2 & ~lsl(1, slot);
}

sead::ThreadMgr::~ThreadMgr()
{
    s32 isAllDone;
    sead::ListNode* next = mList.mStartEnd.mNext;
    while ((s32)next != (s32)&mList) {
        s32 thread = field<s32>(next, 0x8);
        vcall<void>(thread, 0x18, 0);
        next = next->mNext;
    }
    do {
        sead::ListNode* next2 = mList.mStartEnd.mNext;
        isAllDone = 1;
        while ((s32)next2 != (s32)&mList) {
            s32 waitedThread = field<s32>(next2, 0x8);
            next2 = next2->mNext;
            s32 state = field<s32>(waitedThread, 0x74);
            isAllDone = isAllDone & (state == 3 || state == 4 ? 1 : 0);
        }
        nn::os::Thread::yield();
    } while (isAllDone == 0);
    sead::ListNode* next3 = mList.mStartEnd.mNext;
    while ((s32)next3 != (s32)&mList) {
        s32 destroyedThread = field<s32>(next3, 0x8);
        vcall<void>(destroyedThread, 0x1C);
        next3 = next3->mNext;
    }
}
