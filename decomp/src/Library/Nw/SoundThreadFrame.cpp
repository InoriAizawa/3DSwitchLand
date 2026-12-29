#include "Library/Nw/SoundThreadFrame.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndSoundThreadTick.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/SoundThreadInstance.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SoundThread::frameCallback(nw::snd::internal::driver::SoundThread* thread, s32 a1, s32 a2, s32 a3)
{
    s32 scopedLock[1];
    nn::os::Tick tick;
    s32 isEnd3;
    s32 isEnd4;
    s32 isEnd;
    s32 isEnd2;
    if (thread->mIsProfiling == 1) {
        field<s32>(&tick, 0x0) = 0;
        field<s32>(&tick, 0x4) = 0;
        tick = nn::snd::getSoundThreadTick();
        s32 profileCount = thread->mProfileCount;
        if (profileCount < thread->mProfileCapacity) {
            copy<2>((void*)(thread->mProfileBuffer + (profileCount << 3)), &tick);
            thread->mProfileCount++;
        }
        thread->recordProfile(&tick);
    }
    field<s32>(scopedLock, 0x0) = a3;
    new (scopedLock) nn::os::BarrierScopedLock(&thread->mLock);
    nw::ut::internal::LinkListNode* next = thread->mSoundFrameCallbacks.mNode.mNext;
    s32 isEmpty = next != &thread->mSoundFrameCallbacks.mNode ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            vcall<void>(((u8*)linkListNode + -0x4), 0x8);
            isEnd = next != &thread->mSoundFrameCallbacks.mNode ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    nw::ut::internal::LinkListNode* next2 = thread->mPlayerCallbacks.mNode.mNext;
    s32 isEmpty2 = next2 != &thread->mPlayerCallbacks.mNode ? 0 : 1;
    if ((isEmpty2 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode2 = next2;
            next2 = next2->mNext;
            vcall<void>(((u8*)linkListNode2 + -0x4), 0xC);
            isEnd2 = next2 != &thread->mPlayerCallbacks.mNode ? 0 : 1;
        } while ((isEnd2 ^ 1) != 0);
    }
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    sHardwareManager.update();
    nw::snd::internal::DriverCommandManager::getInstance()->processCommand();
    nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()->processCommand();
    nw::ut::internal::LinkListNode* next3 = thread->mPlayerCallbacks.mNode.mNext;
    s32 isEmpty3 = next3 != &thread->mPlayerCallbacks.mNode ? 0 : 1;
    if ((isEmpty3 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode3 = next3;
            next3 = next3->mNext;
            vcall<void>(((u8*)linkListNode3 + -0x4), 0x8);
            isEnd3 = next3 != &thread->mPlayerCallbacks.mNode ? 0 : 1;
        } while ((isEnd3 ^ 1) != 0);
    }
    nw::snd::internal::driver::ChannelManager::getInstance()->updateAll();
    nw::snd::internal::Util::calcRandom();
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->updateAll();
    nw::ut::internal::LinkListNode* next4 = thread->mSoundFrameCallbacks.mNode.mNext;
    s32 isEmpty4 = next4 != &thread->mSoundFrameCallbacks.mNode ? 0 : 1;
    if ((isEmpty4 ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode4 = next4;
            next4 = next4->mNext;
            vcall<void>(((u8*)linkListNode4 + -0x4), 0xC);
            isEnd4 = next4 != &thread->mSoundFrameCallbacks.mNode ? 0 : 1;
        } while ((isEnd4 ^ 1) != 0);
    }
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)scopedLock))->~BarrierScopedLock();
}
