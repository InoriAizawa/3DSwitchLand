#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::snd::internal::driver::MultiVoiceManager::getVoiceNum()
{
    s32 v3;
    s32 v9;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    nn::os::CriticalSection* criticalSection = &nw::snd::internal::driver::SoundThread::getInstance()->mLock;
    s32 v = 1;
    if (tls() != criticalSection->mOwner) {
        do {
            s32 v2 = ldrex((s32)criticalSection);
            if (v2 <= 0) {
                clrex();
                v = 0;
                break;
            }
            v3 = strex(-v2, (s32)criticalSection);
        } while (v3 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (v != 0) {
            criticalSection->mOwner = tls();
        } else {
            criticalSection->enterImpl();
        }
    }
    criticalSection->mLockCount++;
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    s32 v6 = 0;
    s32 v7 = next != &mPriorityList.mNode ? 0 : 1;
    if ((v7 ^ 1) != 0) {
        do {
            s32 v8 = field<s32>(next, -0x50);
            next = next->mNext;
            v6 += v8;
            v9 = next != &mPriorityList.mNode ? 0 : 1;
        } while ((v9 ^ 1) != 0);
    }
    nw::snd::internal::driver::SoundThread* instance3 = nw::snd::internal::driver::SoundThread::getInstance();
    s32 v10 = instance3->mLock.mLockCount - 1;
    instance3->mLock.mLockCount = v10;
    if (v10 == 0) {
        instance3->mLock.mOwner = 0;
        do {
            v11 = ldrex((s32)&instance3->mLock);
            v12 = strex(-v11, (s32)&instance3->mLock);
        } while (v12 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-v11 > 1) v13 = svc<0x22, 0x3f>(v14, sAddressArbiter, (s32)&instance3->mLock, 0, 1, v6, 0);
    }
    return v6;
}
