#include "Library/Nn/AppletErrEula.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Clears the parameters of the error and license agreement applet.
void nn::applet::initErrEulaParam(ErrEulaParam* param)
{
    param->mErrorType = 0;
    param->mErrorCode = 0;
    param->mUpperScreenFlag = 0;
    param->mLanguage = 0;
    __aeabi_memclr(&param->unkC, 0xED8);
    param->mIsHomeButton = false;
    param->mIsSoftwareReset = false;
    param->mIsAppJump = false;
    __aeabi_memclr((u8*)param + 0xEE7, 0x89);
    param->mReturnCode = 0;
    param->mEulaVersion = 0;
    param->mReserved.clear();
}

void nn::applet::startErrEula(u8* wakeupState, ErrEulaParam* param)
{
    s32 senderId;
    u32 readSize;
    readSize = 0;
    senderId = 0;
    for (;;) {
        s32 result = nn::applet::prepareToStartLibraryApplet(0x406);
        if ((result >> 0x1F) + 1 != 0 || result == (s32)(s32)0xC8A0CFFC) break;
        if (result == (s32)(s32)0xE0A0CC08) nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
    nn::applet::startLibraryApplet(0x406, param, 0xF80, sNoHandle);
    *wakeupState = nn::applet::waitForStarting(&senderId, param, 0xF80, &readSize, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
}

void nn::applet::preloadErrEula()
{
    for (;;) {
        s32 result = nn::applet::preloadLibraryApplet(0x406);
        if ((result >> 0x1F) + 1 != 0 || result == (s32)(s32)0xC8A0CFFC) break;
        if (result == (s32)(s32)0xE0A0CC08) nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
}

void nn::applet::waitForPreloadedErrEula()
{
    nn::applet::waitForPreloadedLibraryApplet(0x406);
}
