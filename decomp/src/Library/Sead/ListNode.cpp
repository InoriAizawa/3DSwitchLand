#include "Library/Sead/ListNode.hpp"

#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/Os/ThreadArgument.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::Heap* sead::HeapMgr::findContainHeap(void* memory)
{
    sead::Heap* heap;
    sead::Heap** rootHeap = sRootHeaps;
    sead::Heap** end = &rootHeap[sRootHeapNum];
    while (rootHeap != end) {
        heap = sead::findContainHeap(*rootHeap, memory);
        if (heap) return heap;
        rootHeap = &rootHeap[1];
    }
    heap = NULL;
    return heap;
}

void sead::ListNode::insertFront(sead::ListNode* node)
{
    sead::ListNode* prev = mPrev;
    mPrev = node;
    node->mNext = this;
    node->mPrev = prev;
    if (prev) prev->mNext = node;
}

void sead::ListNode::erase()
{
    sead::ListNode* prev = mPrev;
    if (prev) prev->mNext = mNext;
    sead::ListNode* next = mNext;
    if (next) next->mPrev = mPrev;
    mNext = NULL;
    mPrev = NULL;
}

s32 nn::applet::ipcIsRegistered(s32 appletId, u8* isRegistered)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0x90040;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *isRegistered = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

void abort()
{
    nn::dbg::breakAsPanic();
}

void nn::dbg::breakAsPanic()
{
    nn::svc::Break(0);
}

void nn::os::sleep(s32 nanosecondsLow, s32 nanosecondsHigh)
{
    if (nanosecondsHigh - (((u32)nanosecondsLow >= 0x3477) ^ 1) >= 0) {
        nn::svc::SleepThread(nanosecondsLow, nanosecondsHigh);
        return;
    }
    nn::os::spin((s32)((s64)((u64)(u32)nanosecondsHigh * (u32)0x44A2FA85)) + (s32)((s64)((u64)(u32)0 * (u32)nanosecondsLow)) + (s32)(((s64)((u64)(u32)nanosecondsLow * (u32)0x44A2FA85)) >> 32));
}

bool nn::os::LightEvent::tryWait()
{
    s32 eventState;
    s32 isStoreFailed;
    if (mState != 1) {
        do {
            eventState = ldrex((s32)this);
            if (eventState != 0) {
                clrex();
                break;
            }
            isStoreFailed = strex(-1, (s32)this);
        } while (isStoreFailed != 0);
        if (eventState != 0) return false;
    }
    return true;
}

void* constructArray(void* array, void* constructor, s32 elementSize, s32 num)
{
    s32 restNum = num;
    if (constructor) {
        void* element = array;
        for (;;) {
            restNum--;
            if ((u32)(restNum + 1) < 1) break;
            ((void (*)(s32))constructor)((s32)element);
            element = (u8*)element + elementSize;
        }
    }
    return array;
}

void nn::applet::sendSleepQueryReply(s32 reply)
{
    s32 v10;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcReplySleepQuery(sAppletId, reply);
    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    s32 releaseResult = ::svc<0x14, 0x1>(v10, sAptMutex);
    if ((s32)((u32)releaseResult >> 0x1F) == 0) return;
    nn::err::handleFailedResult(releaseResult);
}

s32 nn::gxlow::releaseRight()
{
    if (!nn::gxlow::isInitialized()) return 0x202BF8;
    return nn::gxlow::ipcReleaseRight(nn::gxlow::getSession());
}

void nn::applet::sleepIfShellClosed()
{
    nn::applet::callAppletUtility(4, NULL, 0, NULL, 0, NULL);
}

s32 nn::svc::WaitSynchronizationN(s32* index, nn::Handle* handles, s32 num, bool isWaitAll, s32 timeoutLow, s32 timeoutHigh)
{
    s32 v2;
    s32 result = ::svc<0x25, 0x1f>(v2, timeoutLow, (s32)handles, num, isWaitAll, timeoutHigh);
    *index = v2;
    return result;
}

s32 nn::ndm::suspendDaemons(u32 daemons)
{
    return nn::ndm::ipcSuspendDaemons(daemons);
}
