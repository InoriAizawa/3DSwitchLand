#include "Library/Sead/FrameHeapAlloc.hpp"

#include "Library/Nn/MessageBox.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/Heap.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void* sead::FrameHeap::resizeBack(void* memory, u32 size)
{
    return NULL;
}

void* sead::FrameHeap::resizeFront(void* memory, u32 size)
{
    return NULL;
}

void sead::FrameHeap::free(void* memory)
{

}

u32 sead::FrameHeap::adjust()
{
    u8* newSize;
    u8* result;
    C_003DA754* parentHeap = mParent;
    if (!parentHeap) {
        result = (u8*)mSize;
    } else {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        if ((u8)mDirection == 1) {
            newSize = (u8*)mSize;
            if (&newSize[(s32)mStart] != mTailPtr) goto L28;
            u8* startAddress = getStartAddress();
            newSize = &mHeadPtr[(s32)startAddress * -1];
            C_003DA754* tailParent = mParent;
            if (tailParent->resizeBack(mStart, (s32)newSize)) {
                u8* headPtr = mHeadPtr;
                mSize = (s32)newSize;
                mTailPtr = headPtr;
                goto L28;
            }
        } else if (mStart == mHeadPtr) {
            u8* endAddress = getEndAddress();
            newSize = &endAddress[(s32)mTailPtr * -1];
            C_003DA754* headParent = mParent;
            if (headParent->resizeFront(mStart, (s32)newSize)) {
                u8* tailPtr = mTailPtr;
                mHeadPtr = tailPtr;
                mStart = tailPtr;
                mSize = (s32)newSize;
                goto L28;
            }
        }
        newSize = (u8*)mSize;
    L28:;
        if (criticalSection) criticalSection->unlock();
        result = newSize;
    }
    return (s32)result;
}

void sead::FrameHeap::destroy()
{
    C_003DA754* parent = mParent;
    u8* start = mStart;
    this->~FrameHeap();
    if (parent && parent->isFreeable()) parent->free(start);
}

void sead::FrameHeap::freeAll()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockEnabled = mFlags & 1;
    if (isLockEnabled != 0) isLockEnabled = 1;
    if (isLockEnabled != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    dispose_(NULL, NULL);
    s8 direction = mDirection;
    u8* start = mStart;
    if (direction == 1) start = &start[120];
    mHeadPtr = start;
    mTailPtr = direction == 1 ? &mStart[mSize] : &mStart[mSize - 120];
    if (!criticalSection) return;
    criticalSection->unlock();
}

void* sead::FrameHeap::tryAlloc(u32 size, s32 alignment)
{
    s32 arg[6];
    s32 address;
    void* allocFailedCallback = NULL;
    sead::HeapMgr* heapMgr = sHeapMgr;
    if (heapMgr) {
        allocFailedCallback = heapMgr->mAllocFailedCallback;
        if (allocFailedCallback) {
            field<s32>(arg, 0x0) = (s32)this;
            field<s32>(arg, 0x4) = size;
            field<s32>(arg, 0x8) = alignment;
        }
    }
    if (size < 4) size = 4;
    s32 allocSize = (s32)size + 3 & ~3;
    s32 absAlignment = alignment <= 0 ? -alignment : alignment;
    s32 alignmentError = absAlignment & absAlignment - 1;
    if (alignmentError == 0) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 allocAlignment = mDirection * alignment;
        if (allocFailedCallback) {
            field<s32>(arg, 0xC) = allocSize;
            field<s32>(arg, 0x10) = allocAlignment;
        }
        if (allocAlignment < 0) {
            u8* tailPtr = mTailPtr;
            if (tailPtr < &tailPtr[allocSize * -1]) {
                if (allocFailedCallback) vcall<void>(allocFailedCallback, 0x0, (s32)arg);
                if (!criticalSection) return NULL;
                goto L42;
            }
            address = (s32)&tailPtr[allocSize * -1] & ~(-allocAlignment - 1);
            if ((u32)address < (u32)(s32)mHeadPtr) {
                if (allocFailedCallback) vcall<void>(allocFailedCallback, 0x0, (s32)arg);
                if (criticalSection) goto L42;
                return NULL;
            }
            mTailPtr = (u8*)address;
        } else {
            address = (s32)&mHeadPtr[allocAlignment - 1] & ~(allocAlignment - 1);
            s32 newHead = address + allocSize;
            if ((u32)newHead < (u32)address) {
                if (allocFailedCallback) vcall<void>(allocFailedCallback, 0x0, (s32)arg);
                if (!criticalSection) return NULL;
                goto L42;
            }
            if ((u32)(s32)mTailPtr < (u32)newHead) {
                if (allocFailedCallback) vcall<void>(allocFailedCallback, 0x0, (s32)arg);
                if (!criticalSection) return NULL;
                goto L42;
            }
            mHeadPtr = (u8*)newHead;
        }
        if (criticalSection) criticalSection->unlock();
        return (void*)address;
    L42:;
        criticalSection->unlock();
    } else if (allocFailedCallback) {
        field<s32>(arg, 0xC) = allocSize;
        field<s32>(arg, 0x10) = alignment;
        vcall<void>(allocFailedCallback, 0x0, (s32)arg);
    }
    return NULL;
}

sead::FrameHeap::~FrameHeap()
{
    destruct_();
}

bool sead::FrameHeap::isFreeable()
{
    return false;
}

u8* sead::FrameHeap::getEndAddress()
{
    return &mStart[mSize];
}

u8* sead::FrameHeap::getStartAddress()
{
    return mStart;
}

u32 sead::FrameHeap::getMaxAllocatableSize(s32 alignment)
{
    s32 absAlignment = alignment > 0 ? alignment : -alignment;
    s32 alignmentError = absAlignment - 1 & absAlignment;
    if (alignmentError == 0) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        u8* tailPtr = mTailPtr;
        s32 alignedHead = (s32)&mHeadPtr[absAlignment - 1] & ~(absAlignment - 1);
        if ((u32)alignedHead <= (u32)(s32)tailPtr) {
            if (criticalSection) criticalSection->unlock();
            return (s32)&tailPtr[alignedHead * -1];
        }
        if (criticalSection) criticalSection->unlock();
    }
    return 0;
}

bool sead::FrameHeap::isInclude(void* address)
{
    s8 direction = mDirection;
    u8* start = mStart;
    u32 size = mSize;
    u8* dataStart = direction != 1 ? start : &start[120];
    return (u32)address < (u32)dataStart || (u32)(direction == 1 ? &start[size] : &start[size - 120]) <= (u32)address ? 0 : 1;
}
