#include "Library/Sead/SoundHeap.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nw/FrameHeapState.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/SoundHeap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D7FE8[];
extern s32 sUnusedFillValue;

void nw::ut::FrameHeap::initializeBase(s32 magic, void* start, void* end, s32 options)
{
    mStart = start;
    mEnd = end;
    mMagic = magic;
    mOptions = (u8)options;
    if (((u8)options & 2) != 0) __aeabi_memset(start, (s32)((u8*)end + -(s32)start), sUnusedFillValue);
    nw::ut::internal::LinkListImpl* linkListImpl = &sHeaps;
    nw::ut::FrameHeap* frameHeap = nw::ut::FrameHeap::findContaining(linkListImpl, this);
    if (frameHeap) linkListImpl = &frameHeap->mChildren;
    linkListImpl->insert(&linkListImpl->mNode, &mLink);
}

// Mode 1 gives back everything from the head, mode 2 everything from the tail.
void nw::ut::FrameHeap::free(s32 mode)
{
    if ((mode & 1) != 0) {
        void* start = mStart;
        fillFreed(start, (s32)((u8*)mHead + -(s32)start));
        mHead = mStart;
        mStates = NULL;
    }
    if ((mode & 2) != 0) {
        void* tail = mTail;
        fillFreed(tail, (s32)((u8*)mEnd + -(s32)tail));
        nw::ut::FrameHeapState* states = mStates;
        while (states) {
            states->mTail = mEnd;
            states = states->mPrevious;
        }
        mTail = mEnd;
    }
}

nw::ut::FrameHeap* nw::ut::FrameHeap::create(void* start, u32 size, s32 options)
{
    void* alignedEnd = (void*)((s32)((u8*)start + size) & ~3);
    nw::ut::FrameHeap* frameHeap = (nw::ut::FrameHeap*)((s32)((u8*)start + 0x3) & ~3);
    if ((s32)((u8*)frameHeap + -(s32)alignedEnd) > 0 || (u32)(s32)((u8*)alignedEnd + -(s32)frameHeap) < 0x34) return NULL;
    if (frameHeap) {
        frameHeap->mLink.mNext = NULL;
        frameHeap->mLink.mPrev = NULL;
        frameHeap->mChildren.mCount = 0;
        frameHeap->mChildren.mNode.mNext = &frameHeap->mChildren.mNode;
        field<s32>(frameHeap, 0x0) = (s32)data_003D7FE8;
        frameHeap->mChildren.mNode.mPrev = &frameHeap->mChildren.mNode;
    }
    frameHeap->initializeBase(0x46524D48, (u8*)frameHeap + 0x34, alignedEnd, options);
    frameHeap->mHead = frameHeap->mStart;
    frameHeap->mTail = frameHeap->mEnd;
    frameHeap->mStates = NULL;
    return frameHeap;
}

bool nw::snd::internal::FrameHeap::create(void* start, u32 size)
{
    if (mHeap) {
        clearSection();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }
    void* alignedStart = (void*)((s32)((u8*)start + 0x3) & ~3);
    if ((u32)(s32)alignedStart <= (u32)(s32)((u8*)start + size)) {
        nw::ut::FrameHeap* frameHeap = nw::ut::FrameHeap::create(alignedStart, (s32)((u8*)start + size - (s32)alignedStart), 0);
        mHeap = frameHeap;
        if (frameHeap && newSection()) return true;
    }
    return false;
}

void nw::snd::internal::FrameHeap::destroy()
{
    if (mHeap) {
        clearSection();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }
}

bool nw::snd::SoundHeap::create(void* start, u32 size)
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    s32 isCreated = mFrameHeap.create(start, size);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return isCreated;
}

void nw::snd::SoundHeap::destroy()
{
    s32 clearLock[1];
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    if (!mFrameHeap.mHeap) {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        return;
    }
    new (clearLock) nn::os::ScopedLock(&mLock);
    mFrameHeap.clear();
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)clearLock))->~ScopedLock();
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    instance->waitCommandReply(instance->flushCommand(true));
    mFrameHeap.destroy();
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
}

sead::SoundHeap::SoundHeap(s32 size, sead::Heap* heap)
{
    s32 heapSize = size;
    sead::Heap* parentHeap = heap;
    mBuffer = NULL;
    mDataMgr = NULL;
    mSoundArchive = 0;
    if (!parentHeap) parentHeap = sead::Heap::getCurrent();
    if (heapSize == 0) heapSize = vcall<s32>(parentHeap, 0x38, 32) - 32;
    void* newBuffer = allocFromHeap(heapSize, parentHeap, 32);
    mBuffer = newBuffer;
    create(newBuffer, heapSize);
}

sead::SoundHeap::~SoundHeap()
{
    destroy();
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}
