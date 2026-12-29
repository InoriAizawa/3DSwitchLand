enum {
    cResult_NoQueue = 0xD8A02BF8,
    cResult_NoInterrupt = 0x2BEF,
    cResult_InterruptsLost = 0xD8A02A02,
};

static bool tryEnterSection(nn::os::CriticalSection& section)
{
    s32 value;
    do {
        value = ldrex((s32)&section.mLock);
        if (value <= 0) {
            clrex();
            return false;
        }
    } while (strex(-value, (s32)&section.mLock) != 0);
    return true;
}

static void enterSection(nn::os::CriticalSection& section)
{
    if (tls() != section.mOwner) {
        if (tryEnterSection(section)) {
            section.mOwner = tls();
        } else {
            section.enterImplWithoutBarrier();
        }
    }
    section.mLockCount++;
}

static void leaveSection(nn::os::CriticalSection& section)
{
    enum { cArbitrationType_Signal = 0 };

    if (--section.mLockCount != 0) return;
    section.mOwner = 0;
    s32 value;
    do {
        value = -ldrex((s32)&section.mLock);
    } while (strex(value, (s32)&section.mLock) != 0);
    if (value > 1) {                                                        // others wait: wakes one
        s32 unused;
        ::svc<0x22, 0xF>(unused, sAddressArbiter, (s32)&section.mLock, cArbitrationType_Signal, 1);
    }
}

static void checkResult(s32 result)
{
    if (result < 0) nn::err::handleFailedResult(result);
}

// The memory that the system shares holds the first interrupt's place, their number, whether some were lost, and behind twelve bytes
// a ring of 52 interrupts.
static s32 popInterrupt(nn::gxlow::InterruptReceiver* receiver, u8* outInterrupt)
{
    const u8* shared = (const u8*)receiver->mQueueAddress;
    if (shared == NULL) return cResult_NoQueue;
    if (shared[1] == 0) return cResult_NoInterrupt;
    *outInterrupt = shared[12 + shared[0]];

    s32 header;
    do {
        header = ldrex(receiver->mQueueAddress);
        u8 first = ((u8)header + 1u) % 52;
        u8 num = (u8)(header >> 8) - 1;
        header = (header & ~0xFFFF) | num << 8 | first;
    } while (strex(header, receiver->mQueueAddress) != 0);
    return ((const u8*)receiver->mQueueAddress)[2] == 1 ? cResult_InterruptsLost : 0;
}

void nn::gxlow::InterruptReceiver::run()
{
    enum { cWaitState_Waiting = 1, cWaitState_Signaled = 2 };

    for (;;) {
        s32 signaledIndex;
        nn::Handle event;
        event.mValue = mEvent;
        checkResult(nn::svc::WaitSynchronizationN(&signaledIndex, &event, 1, false, -1, -1));
        s32 unused;
        checkResult(::svc<0x19, 0x1>(unused, mEvent));                         // ClearEvent
        if (mIsEnding) return;

        u8 interrupt;
        while (popInterrupt(this, &interrupt) != cResult_NoInterrupt) {
            enterSection(mLock);
            void (*handler)() = (void (*)())mHandlers[interrupt];
            if (handler != NULL) handler();
            u8 waitState = mWaitState;
            mWaitState = cWaitState_Signaled;
            if (waitState == cWaitState_Waiting) mInterruptEvent.signal();
            leaveSection(mLock);
        }
    }
}
