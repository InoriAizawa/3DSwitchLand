#include "Library/Nn/GxlowDisplayCapture.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::gxlow::ipcImportDisplayCaptureInfo(s32* session, nn::applet::DisplayCaptureInfo* info)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x180000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        copy<6>(info, (void*)(tls() + 0x88));
        copy<2>(&info->mLowerFormat, (void*)(tls() + 0xA0));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

// Starts the system applet that was asked for, or goes to the HOME Menu if there is none.
s32 nn::applet::leaveToSystemApplet()
{
    s32 homeMenuId;
    s32 requestedId;
    if (nn::applet::getAppletType() == 0 || nn::applet::getAppletType() == 2) nn::applet::cancelLibraryApplet(false, NULL);
    void* leaveCallback = sLeaveCallback;
    if (leaveCallback) ((void (*)(s32))leaveCallback)((s32)sLeaveCallbackArg);
    nn::applet::getAppletManInfo(2, NULL, &requestedId, &homeMenuId, NULL);
    s32 appletId = requestedId;
    if (appletId != 0 && appletId != homeMenuId) {
        nn::applet::prepareToStartSystemApplet(appletId);
        nn::applet::startSystemApplet(requestedId, NULL, 0, sNoHandle);
    } else {
        nn::applet::prepareToJumpToHomeMenu();
        nn::applet::jumpToHomeMenu(NULL, 0, sNoHandle);
    }
    return 1;
}
