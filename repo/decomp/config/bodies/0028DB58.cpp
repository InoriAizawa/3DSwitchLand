static void unlockSession()
{
    s32 unused;
    s32 result = ::svc<0x14, 0x1>(unused, sAptMutex);                      // ReleaseMutex
    if (result < 0) nn::err::handleFailedResult(result);
}

bool nn::applet::cancelParameter(bool checksSender, s32 senderId, bool checksReceiver, s32 receiverId)
{
    bool isCanceled;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcCancelParameter(checksSender, senderId, checksReceiver, receiverId, &isCanceled);
    if (result < 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    unlockSession();
    return isCanceled;
}
