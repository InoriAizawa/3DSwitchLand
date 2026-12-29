enum { cAppletType_Application = 0, cAppletType_System = 2, cAppletType_Mask = 7 };

enum { cAppletId_AnySystemLibraryApplet = 0x200, cAppletId_AnyLibraryApplet = 0x400 };

static void unlockSession()
{
    s32 unused;
    s32 result = ::svc<0x14, 0x1>(unused, sAptMutex);                      // ReleaseMutex
    if (result < 0) nn::err::handleFailedResult(result);
}

static bool hasLibraryApplet(s32 anyId)
{
    u8 isRegistered;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcIsRegistered(anyId, &isRegistered);
    if (result < 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    unlockSession();
    return isRegistered != 0;
}

s32 nn::applet::cancelLibraryApplet(bool isApplicationEnd, u8* wakeupState)
{
    enum { cTransitionState_CancelLibraryApplet = 3 };

    if (wakeupState != NULL) *wakeupState = 0;
    if ((sAppletAttributes & cAppletType_Mask) == cAppletType_Application && !hasLibraryApplet(cAppletId_AnyLibraryApplet)) return 0;
    if ((sAppletAttributes & cAppletType_Mask) == cAppletType_System && !hasLibraryApplet(cAppletId_AnySystemLibraryApplet)) return 0;

    sTransitionState = cTransitionState_CancelLibraryApplet;
    sIsCancelForApplicationEnd = isApplicationEnd;
    s32 result = nn::applet::callWithSession((void*)&nn::applet::cancelLibraryAppletImpl, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    if (result == 0) {
        s32 state = nn::applet::waitForStarting(NULL, NULL, 0, NULL, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
        if (wakeupState != NULL) *wakeupState = state;
    }
    return result;
}
