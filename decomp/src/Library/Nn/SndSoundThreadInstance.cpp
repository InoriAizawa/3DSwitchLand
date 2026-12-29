#include "Library/Nn/SndSoundThreadInstance.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sSndSoundThreadGuard;
extern nn::snd::SoundThread sSndSoundThread;
extern s32 data_00427EA4;

nn::snd::SoundThread* nn::snd::SoundThread::getInstance()
{
    if ((sSndSoundThreadGuard & 1) == 0 && __cxa_guard_acquire(&sSndSoundThreadGuard)) {
        (s32&)sSndSoundThread = 0;
        data_00427EA4 = 0;
        sSndSoundThread.mThread.mHandle = 0;
        sSndSoundThread.mThread.mCanFinalize = true;
        sSndSoundThread.mAuxThread.mHandle = 0;
        sSndSoundThread.mAuxThread.mCanFinalize = true;
        sSndSoundThread.mLock.mLock = 0;
        sSndSoundThread.mLock.mOwner = 0;
        sSndSoundThread.mLock.mLockCount = -1;
        sSndSoundThread.mAuxStartEvent.mState = 0;
        sSndSoundThread.mAuxDoneEvent.mState = 0;
        sSndSoundThread.mIsCreated = false;
        sSndSoundThread.mIsAuxCreated = false;
        sSndSoundThread.mIsTickEnabled = false;
        sSndSoundThread.mCore = 0;
    }
    return &sSndSoundThread;
}

void nn::snd::DspInterface::waitForSync()
{
    s32 signaledIndex;
    nn::Handle handle;
    s32 isStoreFailed;
    s32 v11;
    s32 lockValue2;
    s32 isStoreFailed2;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 lockValue = ldrex((s32)&mLock);
            if (lockValue <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-lockValue, (s32)&mLock);
        } while (isStoreFailed != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImpl();
        }
    }
    mLock.mLockCount++;
    handle.mValue = mInterruptEvent;
    s32 waitResult = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, -1);
    if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
    s32 clearResult = ::svc<0x19, 0x1>(v11, mInterruptEvent);
    if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailedResult(clearResult);
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            lockValue2 = ldrex((s32)&mLock);
            isStoreFailed2 = strex(-lockValue2, (s32)&mLock);
        } while (isStoreFailed2 != 0);
        set_cp15<7, 10, 0, 4>(0);
        if (-lockValue2 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

void nn::snd::MasterSettings::getAuxCallback(s32 bus, s32* outCallback, s32* outArg)
{
    s32 busSettings = (s32)((u8*)this + bus * 4);
    *outCallback = field<s32>(busSettings, 0x10);
    *outArg = field<s32>(busSettings, 0x18);
}
