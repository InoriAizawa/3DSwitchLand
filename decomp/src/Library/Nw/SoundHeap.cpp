#include "Library/Nw/FrameHeapBlock.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundHeap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// The callback is told when the block goes away.
void* nw::snd::internal::FrameHeap::alloc(u32 size, s32 disposeCallback, s32 callbackArg)
{
    void* block = mHeap->alloc((s32)((s32)size + 0x1F & ~0x1F) + 32, 32);
    if (block) {
        field<s32>(block, 0x0) = 0;
        field<s32>(block, 0x4) = 0;
        field<s32>(block, 0x8) = (s32)((u8*)block + 0x20);
        field<s32>(block, 0xC) = size;
        field<s32>(block, 0x10) = disposeCallback;
        field<s32>(block, 0x14) = callbackArg;
        nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((u8*)mSections.mNode.mPrev + 0x8);
        linkListImpl->insert(&linkListImpl->mNode, (nw::ut::internal::LinkListNode*)block);
        block = (u8*)block + 0x20;
    }
    return block;
}

nw::snd::internal::FrameHeap::FrameHeap()
{
    mHeap = NULL;
    mSections.mCount = 0;
    mSections.mNode.mNext = &mSections.mNode;
    mSections.mNode.mPrev = &mSections.mNode;
}

nw::snd::internal::FrameHeap::~FrameHeap()
{
    if (mHeap) {
        clearSection();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }
}

void* nw::snd::SoundHeap::alloc(u32 size)
{
    s32 innerLock[1];
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    new (innerLock) nn::os::ScopedLock(&mLock);
    void* memory = mFrameHeap.alloc(size, (s32)&nw::snd::SoundHeap::disposeCallback, 0);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)innerLock))->~ScopedLock();
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return memory;
}

nw::snd::SoundHeap::SoundHeap()
{
    s32 isFailed;
    mLock.mLock = 0;
    mLock.mOwner = 0;
    mLock.mLockCount = -1;
    do {
        s32 lockValue = ldrex((s32)&mLock);
        isFailed = strex(1, (s32)&mLock);
    } while (isFailed != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}

nw::snd::SoundHeap::~SoundHeap()
{
    s32 innerLock[1];
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    if (mFrameHeap.mHeap) {
        new (innerLock) nn::os::ScopedLock(&mLock);
        mFrameHeap.clear();
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)innerLock))->~ScopedLock();
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        instance->waitCommandReply(instance->flushCommand(true));
        mFrameHeap.destroy();
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    } else {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    }
    mLock.mLockCount = -1;
}
