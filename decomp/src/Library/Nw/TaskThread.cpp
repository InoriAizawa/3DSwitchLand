#include "Library/Nw/TaskThread.hpp"

#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::TaskThread::run()
{
    s32 lockValue;
    s32 isFailed;
    s32 isLocked;
    s32 unlockValue;
    s32 isUnlockFailed;
    s32 v13;
    s32 v14;
    while (!mIsFinishing) {
        nw::snd::internal::TaskManager::getInstance()->waitForTask();
        if (mIsFinishing) break;
        if (tls() != mLock.mOwner) {
            for (;;) {
                lockValue = ldrex((s32)&mLock);
                if (lockValue <= 0) break;
                isFailed = strex(-lockValue, (s32)&mLock);
                if (isFailed != 0) continue;
                isLocked = 1;
            L1F:;
                if (isLocked != 0) {
                    mLock.mOwner = tls();
                    goto L25;
                }
                mLock.enterImplWithoutBarrier();
                goto L25;
            }
            clrex();
            isLocked = 0;
            goto L1F;
        }
    L25:;
        mLock.mLockCount++;
        nw::snd::internal::TaskManager::getInstance()->executeTasks();
        s32 lockCount = mLock.mLockCount - 1;
        mLock.mLockCount = lockCount;
        if (lockCount == 0) {
            mLock.mOwner = 0;
            do {
                unlockValue = ldrex((s32)&mLock);
                isUnlockFailed = strex(-unlockValue, (s32)&mLock);
            } while (isUnlockFailed != 0);
            if (-unlockValue > 1) v13 = svc<0x22, 0x3f>(v14, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
        }
        nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()->recvCommandReply();
    }
}
