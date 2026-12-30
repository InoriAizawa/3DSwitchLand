extern const char data_003A200C[];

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

s32 nn::ndm::initialize()
{
    enterSection(sNdmLock);
    if (sNdmInitializeCount == 0) {
        nn::srv::initialize();
        s32 result = nn::srv::GetServiceHandle((nn::Handle*)&sNdmSession, data_003A200C, strlen(data_003A200C), 0);
        if (result < 0) {
            leaveSection(sNdmLock);
            return result;
        }
    }
    ++sNdmInitializeCount;
    leaveSection(sNdmLock);
    return 0;
}
