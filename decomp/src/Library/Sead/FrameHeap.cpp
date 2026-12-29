#include "Library/Sead/FrameHeap.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/FrameHeapAlloc.hpp"
#include "Library/Sead/Heap.hpp"
#include "Library/Sead/MessageQueue.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D9438[];
extern u8 data_003DA874[];
extern u8 data_003DABBC[];

sead::Heap* sead::FrameHeap::create(u32 size, const sead::SafeString& name, sead::Heap* parent, s32 direction, bool isLockEnabled)
{
    sead::Heap* current;
    sead::Heap* heap2;
    sead::Heap* heap = parent;
    u32 heapSize = size;
    if (!heap) {
        current = sead::Heap::getCurrent();
        heap = current;
        if (!heap) return current;
    }
    if ((s32)heapSize == 0) heapSize = vcall<s32>(heap, 0x38, 4);
    s32 alignedSize = (s32)heapSize + 3 & ~3;
    if ((u32)alignedSize < 0x78) {
        current = NULL;
    } else {
        current = (sead::Heap*)vcall<s32>(heap, 0x14, alignedSize, direction << 2);
        if (current) {
            if (direction == 1) {
                new (current) C_003DA754(name, (C_003DA754*)heap, current, alignedSize, direction, isLockEnabled);
                heap2 = current;
                field<s32>(heap2, 0x70) = 0;
                field<s32>(heap2, 0x0) = (s32)data_003DABBC;
                field<s32>(heap2, 0x74) = 0;
            } else {
                sead::Heap* heap4 = &current[alignedSize - 120];
                sead::Heap* heap3 = current;
                if (!&heap3[alignedSize - 120]) {
                    heap2 = NULL;
                } else {
                    new (heap4) C_003DA754(name, (C_003DA754*)heap, current, alignedSize, direction, isLockEnabled);
                    heap2 = heap4;
                    field<s32>(heap2, 0x70) = 0;
                    field<s32>(heap2, 0x0) = (s32)data_003DABBC;
                    field<s32>(heap2, 0x74) = 0;
                }
            }
            sead::Heap* heap5 = heap2;
            sead::CriticalSection* criticalSection = (sead::CriticalSection*)((u8*)heap2 + 0x50);
            sead::CriticalSection* criticalSection2 = NULL;
            s32 usesLock = field<s32>(heap5, 0x6C) & 1;
            if (usesLock != 0) usesLock = 1;
            if (usesLock != 0) {
                criticalSection2 = criticalSection;
                criticalSection->lock();
            }
            s32 head = field<s32>(heap5, 0x18);
            if (field<u8>(heap5, 0x4C) == 1) head += 0x78;
            field<s32>(heap5, 0x70) = head;
            s32 start = field<s32>(heap5, 0x18);
            s32 tailOffset = field<s32>(heap5, 0x1C);
            if (field<u8>(heap5, 0x4C) != 1) tailOffset -= 0x78;
            field<s32>(heap5, 0x74) = start + tailOffset;
            if (criticalSection2) criticalSection2->unlock();
            current = heap5;
        }
    }
    return current;
}

void sead::ThreadMgr::initialize(sead::Heap* heap)
{
    initMainThread_(heap);
}

void sead::ThreadMgr::initMainThread_(sead::Heap* heap)
{
    s32 svcPriority;
    u32 threadId;
    void* mainThread;
    s32 result = nn::svc::GetThreadId(&threadId, cCurrentThread_003A2120);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
    f32 threadId2 = flt(threadId);
    void* memory = newFromHeap(0x84, heap, 4);
    if (!memory) {
        mainThread = NULL;
    } else {
        new (memory) sead::IDisposer();
        new ((u8*)memory + 0x10) sead::SafeString("sead::MainThread");
        field<s32>(memory, 0x0) = (s32)data_003DA874;
        new ((u8*)memory + 0x18) sead::MessageQueue();
        field<s32>(memory, 0x50) = 0;
        field<s32>(memory, 0x54) = 0;
        field<s32>(memory, 0x58) = 0;
        field<s32>(memory, 0x5C) = 0;
        field<s32>(memory, 0x60) = 0;
        field<s32>(memory, 0x64) = 0;
        field<u8>(memory, 0x68) = 1;
        field<s32>(memory, 0x6C) = 0x7FFFFFFF;
        field<f32>(memory, 0x70) = threadId2;
        field<s32>(memory, 0x74) = 1;
        field<s32>(memory, 0x78) = (s32)&sMainThread;
        field<s32>(memory, 0x7C) = 0;
        s32 priorityResult = nn::svc::GetThreadPriority(&svcPriority, *(nn::Handle*)sMainThread.mHandle);
        if ((s32)((u32)priorityResult >> 0x1F) != 0) nn::err::handleFailedResult(priorityResult);
        field<s32>(memory, 0x80) = nn::os::convertSvcToLibraryPriority(svcPriority);
        field<s32>(memory, 0x5C) = (s32)memory;
        ((sead::MessageQueue*)((u8*)memory + 0x18))->allocate(32, heap);
        mainThread = memory;
        field<s32>(memory, 0x0) = (s32)data_003D9438;
    }
    mMainThread = (sead::Thread*)mainThread;
    mThreadPtrTLS.setValue(mainThread);
}
