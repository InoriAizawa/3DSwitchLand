#include "System/HeapFunctions.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s32 data_003E2610;

void appendDisposer(sead::Heap* heap, sead::IDisposer* disposer)
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = field<s32>(heap, 0x6C) & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = (sead::CriticalSection*)((u8*)heap + 0x50);
        ((sead::CriticalSection*)((u8*)heap + 0x50))->lock();
    }
    ((sead::ListNode*)((u8*)heap + 0x3C))->insertFront((sead::ListNode*)((u8*)disposer + field<s32>(heap, 0x48)));
    field<s32>(heap, 0x44)++;
    if (!criticalSection) return;
    criticalSection->unlock();
}

sead::IDisposer::~IDisposer()
{
    sead::Heap* heap = mHeap;
    if ((u32)(s32)heap != (u32)data_003E2610) {
        if (heap) func_002E39A8((S_002E39A8*)heap, this);
        mHeap = (sead::Heap*)data_003E2610;
    }
}

sead::IDisposer::IDisposer()
{
    mHeap = NULL;
    mPrev = NULL;
    mNext = NULL;
    sead::Heap* heap = sHeapMgr->findContainHeap(this);
    mHeap = heap;
    if (heap) appendDisposer(heap, this);
}

void func_002E39A8(S_002E39A8* a0, sead::IDisposer* a1)
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = a0->unk6C & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &a0->unk50;
        a0->unk50.lock();
    }
    ((sead::ListNode*)((u8*)a1 + a0->unk48))->erase();
    a0->unk44--;
    if (!criticalSection) return;
    criticalSection->unlock();
}
