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
    if (value > 1) nn::os::arbitrateAddress(sAddressArbiter, &section.mLock, cArbitrationType_Signal, 1);
}

static s32 connectErrorPort()
{
    if (sErrorPortSession == 0) {
        s32 result = nn::svc::ConnectToPort((nn::Handle*)&sErrorPortSession, cErrorPortName);
        if (result < 0) return result;
    }
    return 0;
}

static void waitForever()
{
    nn::os::LightEvent event;
    event.mState = 0;
    do {
        ldrex((s32)&event.mState);
    } while (strex(-2, (s32)&event.mState) != 0);
    event.wait();
}

// Hands the failure to the system's error screen and doesn't come back unless it was only to be written down.
void nn::err::reportFatalError(nn::err::FatalErrorInfo* info)
{
    enum { cType_OnlyLog = 2 };

    enterSection(sFatalErrorLock);
    if (connectErrorPort() >= 0) {
        nn::svc::GetProcessId(&info->mProcessId, *(const nn::Handle*)&cCurrentProcessHandle);
        s32 session = sErrorPortSession;
        nn::ipcSendParameterBlock(&session, info);
        if (sErrorPortSession != 0) {
            s32 unused;
            ::svc<0x23, 0x1>(unused, sErrorPortSession);                    // CloseHandle
            sErrorPortSession = cInvalidHandle;
        }
    }
    if (info->mType != cType_OnlyLog) waitForever();
    leaveSection(sFatalErrorLock);
}
