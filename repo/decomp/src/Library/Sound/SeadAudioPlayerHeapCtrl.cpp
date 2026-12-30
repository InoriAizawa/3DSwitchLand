#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundHeap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::FrameHeap::loadState(s32 level)
{
    if (level == 0) {
        clearSection();
        mHeap->free(3);
        newSection();
        return;
    }
    while ((s32)mSections.mCount > level) {
        nw::ut::internal::LinkListNode* prev = mSections.mNode.mPrev;
        s32 node = (s32)((u8*)prev + 0xC);
        for (;;) {
            s32 isEnd = node != field<s32>(prev, 0xC) ? 0 : 1;
            if ((isEnd ^ 1) == 0) break;
            node = field<s32>(node, 0x4);
            s32 callback = field<s32>(node, 0x10);
            if (callback != 0) ((void (*)(s32, s32, s32))callback)(field<s32>(node, 0x8), field<s32>(node, 0xC), field<s32>(node, 0x14));
        }
        ((nw::ut::internal::LinkListImpl*)((u8*)prev + 0x8))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(prev, 0xC), (nw::ut::internal::LinkListNode*)((u8*)prev + 0xC));
        mSections.erase(prev);
    }
    mHeap->restoreState(level);
    mHeap->saveState(mSections.mCount);
    newSection();
}

void sead::SoundHeapCtrl::loadState(s32 level, s32 a2, s32 a3)
{
    s32 lock[1];
    nw::snd::SoundHeap* heap = mHeap;
    field<s32>(lock, 0x0) = a3;
    new (lock) nn::os::ScopedLock(&heap->mLock);
    heap->mFrameHeap.loadState(level);
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    instance->waitCommandReply(instance->flushCommand(true));
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
}

s32 sead::SoundHeapCtrl::saveState()
{
    return mHeap->saveState();
}

s32 al::SeadAudioPlayer::getHeapLevel()
{
    s32 heldValue;
    s32 isUnlockFailed;
    s32 result;
    s32 v10;
    nw::snd::SoundHeap* heap = mHeapCtrl->mHeap;
    if (tls() != heap->mLock.mOwner) {
        for (;;) {
            s32 lockValue = ldrex((s32)&heap->mLock);
            if (lockValue <= 0) break;
            s32 isFailed = strex(-lockValue, (s32)&heap->mLock);
            if (isFailed == 0) {
                heap->mLock.mOwner = tls();
                goto L15;
            }
        }
        clrex();
        heap->mLock.enterImplWithoutBarrier();
    }
L15:;
    heap->mLock.mLockCount++;
    s32 level = heap->mFrameHeap.getCurrentLevel();
    s32 lockCount = heap->mLock.mLockCount - 1;
    heap->mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        heap->mLock.mOwner = 0;
        do {
            heldValue = ldrex((s32)&heap->mLock);
            isUnlockFailed = strex(-heldValue, (s32)&heap->mLock);
        } while (isUnlockFailed != 0);
        if (-heldValue > 1) result = svc<0x22, 0x3f>(v10, sAddressArbiter, (s32)&heap->mLock, 0, 1, (s32)&heap->mLock, level);
    }
    return level;
}

s32 nw::snd::internal::FrameHeap::getCurrentLevel()
{
    return (s32)mSections.mCount - 1;
}

void al::SeadAudioPlayer::loadHeapState(s32 level)
{
    mHeapCtrl->loadState(level, 0, 0);
}

s32 al::SeadAudioPlayer::saveHeapState()
{
    return mHeapCtrl->saveState();
}
