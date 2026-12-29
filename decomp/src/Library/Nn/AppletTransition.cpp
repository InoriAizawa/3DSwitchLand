#include "Library/Nn/AppletTransition.hpp"

#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletScreenCapture.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FrameBufferFormat.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Waits until an applet that was asked for ahead of time is registered and loaded.
void nn::applet::waitForPreloadedLibraryApplet(s32 appletId)
{
    s32 appletFlags[2];
    bool wasSleepEnabled = sIsSleepEnabled;
    if (wasSleepEnabled) {
        sIsSleepEnabled = false;
        sSleepReplyState = 3;
        nn::applet::sendSleepQueryReply(0);
    }
    for (;;) {
        bool isFound = nn::applet::getAppletInfo(appletId, NULL, NULL, (u8*)((s32)appletFlags + 4), (u8*)appletFlags, NULL);
        if ((isFound & field<s8>(appletFlags, 0x4) & field<s8>(appletFlags, 0x0)) != 0) break;
        nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
    if (!wasSleepEnabled) return;
    sIsSleepEnabled = true;
    nn::applet::sleepIfShellClosed();
}

// Loads a library applet ahead of time, so that it starts faster later.
s32 nn::applet::preloadLibraryApplet(s32 appletId)
{
    sTransitionState = 2;
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    sPreloadedLibraryAppletId = appletId;
    s32 result = nn::applet::callWithSession((void*)&nn::applet::preloadLibraryAppletImpl, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    return result;
}

s32 nn::applet::startLibraryApplet(s32 appletId, void* param, s32 paramSize, s32 handle)
{
    s32 b1c;
    b1c = handle;
    s32 sAppletAttributes2 = sAppletAttributes;
    if ((sAppletAttributes2 & 7) != 0) {
        if ((sAppletAttributes2 & 7) != 2) return (s32)(s32)0xC8A0CC04;
    } else {
        sIsVramSystemAreaSaved = true;
        nn::gxlow::saveVramSystemArea();
    }
    nn::applet::sendScreensToLibraryApplet(appletId);
    nn::applet::releaseGraphicsRight();
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    sLibraryAppletHandle = &b1c;
    sLibraryAppletParameter = param;
    sLibraryAppletParameterSize = paramSize;
    sLibraryAppletId = appletId;
    s32 result = nn::applet::callWithSession((void*)&nn::applet::startLibraryAppletImpl, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    sLibraryAppletHandle = NULL;
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    sIsAppletActive = false;
    return result;
}

s32 nn::applet::prepareToStartLibraryApplet(s32 appletId)
{
    sTransitionState = 4;
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    sLibraryAppletId = appletId;
    s32 rawResult = nn::applet::callWithSession((void*)&nn::applet::prepareToStartLibraryAppletImpl, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    s32 result = rawResult;
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    if ((s32)(s32)0xFF000000 == rawResult << 0x16) result = 0;
    return result;
}

void nn::applet::copyScreens(s32 buffer, nn::applet::DisplayCaptureInfo* capture, nn::applet::CaptureBufferInfo* info)
{
    if (!capture || !info) return;
    s32 lowerBuffer = info->mLowerLeftOffset + buffer;
    if (!info->mIs3D) {
        nn::applet::copyScreen(lowerBuffer, capture, 1, false);
        nn::applet::copyScreen(info->mUpperLeftOffset + buffer, capture, 0, false);
        return;
    }
    nn::applet::copyScreen(lowerBuffer, capture, 1, false);
    nn::applet::copyScreen(info->mUpperLeftOffset + buffer, capture, 0, false);
    nn::applet::copyScreen(info->mUpperRightOffset + buffer, capture, 0, true);
}

// Copies a screen in blocks of 8 by 8 pixels, the way textures are stored. Screen 0 is the upper one, 1 the lower one.
void nn::applet::copyScreen(s32 buffer, nn::applet::DisplayCaptureInfo* capture, s32 screen, bool isRightEye)
{
    s32 pixelOffsets[8];
    s32 pixelBits;
    s32 v8;
    s32 copyBlock;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 nextColumn;
    s32 screenInfo = (s32)((u8*)capture + screen * 16);
    field<s32>(pixelOffsets, 0x1C) = screen == 0 ? 0x190 : 0x140;
    s32 format = field<s32>(screenInfo, 0x8);
    s32 address = !isRightEye ? field<s32>(screenInfo, 0x0) : field<s32>(screenInfo, 0x4);
    s32 stride = field<s32>(screenInfo, 0xC);
    if (format == 0) {
        pixelBits = 0x18;
    } else {
        s32 pixelSize = 0;
        switch (format) {
        case 0:
            pixelSize = 4;
            break;
        case 1:
            pixelSize = 3;
            break;
        case 2: case 3: case 4:
            pixelSize = 2;
            break;
        default:
            break;
        }
        pixelBits = pixelSize << 3;
    }
    s32 blockSize = pixelBits << 3;
    field<s32>(pixelOffsets, 0x18) = (u32)stride >> 2;
    field<s32>(pixelOffsets, 0x14) = (u32)(blockSize << 1) >> 2;
    switch (format) {
    case 0: case 1:
        v8 = field<s32>(pixelOffsets, 0x18);
        copyBlock = (s32)&nn::applet::copyBlock24Bit;
        field<s32>(pixelOffsets, 0x0) = 0;
        field<s32>(pixelOffsets, 0x4) = (v8 << 2) + 3;
        v10 = field<s32>(pixelOffsets, 0x18);
        field<s32>(pixelOffsets, 0xC) = 3;
        field<s32>(pixelOffsets, 0x8) = v10 << 2;
        break;
    case 2: case 3: case 4:
        v11 = field<s32>(pixelOffsets, 0x18);
        copyBlock = (s32)&nn::applet::copyBlock16Bit;
        field<s32>(pixelOffsets, 0x0) = 0;
        field<s32>(pixelOffsets, 0x4) = (v11 << 2) + 2;
        v12 = field<s32>(pixelOffsets, 0x18);
        field<s32>(pixelOffsets, 0xC) = 2;
        field<s32>(pixelOffsets, 0x8) = v12 << 2;
        break;
    default:
        return;
    }
    field<s32>(pixelOffsets, 0x10) = 0;
    if (buffer != 0) {
        s32 output = buffer;
        s32 column = 0;
        if (field<s32>(pixelOffsets, 0x1C) != 0) {
            s32 inputStep = pixelBits & ~3;
            do {
                s32 input = address;
                s32 row = 0;
                if (0xF0 != 0) {
                    do {
                        ((void (*)(s32, s32, s32, s32))copyBlock)(output, input, field<s32>(pixelOffsets, 0x18), (s32)pixelOffsets);
                        row += 8;
                        input += inputStep;
                        output = output + (blockSize & ~3);
                    } while ((u32)row < 0xF0);
                }
                address = address + (field<s32>(pixelOffsets, 0x18) << 5);
                output = output + (field<s32>(pixelOffsets, 0x14) << 2);
                nextColumn = column + 8;
                column += 8;
            } while ((u32)nextColumn < (u32)field<s32>(pixelOffsets, 0x1C));
        }
    }
}

bool nn::applet::isSleepEnabled()
{
    return sIsSleepEnabled;
}

// Gives a system applet, such as the HOME Menu, the size and format of what the screens show.
s32 nn::applet::sendScreensToSystemApplet(s32 appletId)
{
    nn::applet::DisplayCaptureInfo displayCaptureInfo;
    nn::applet::getDisplayCaptureInfo(&displayCaptureInfo);
    nn::applet::waitForRegistration(appletId, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    sCaptureBufferInfo.mUpperFormat = displayCaptureInfo.mUpperFormat;
    sCaptureBufferInfo.mLowerFormat = displayCaptureInfo.mLowerFormat;
    if (displayCaptureInfo.mUpperLeftAddress != displayCaptureInfo.mUpperRightAddress) {
        sCaptureBufferInfo.mIs3D = true;
    } else {
        sCaptureBufferInfo.mIs3D = false;
    }
    sCaptureBufferInfo.calculateOffsets();
    nn::applet::sendParameter(appletId, 16, (void*)&sCaptureBufferInfo, 32, sNoHandle, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    nn::applet::waitForResponse(appletId, NULL);
    nn::applet::sendCaptureBufferInfo(&sCaptureBufferInfo, 32);
    return 0;
}

s32 nn::gxlow::saveVramSystemArea()
{
    if (!nn::gxlow::isInitialized()) return 0x202BF8;
    return nn::gxlow::ipcSaveVramSystemArea(nn::gxlow::getSession());
}

s32 nn::applet::ipcGetAppletManInfo(s32 position, u8* activePosition, s32* requestedId, s32* homeMenuId, s32* activeId)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x50040;
    field<u8>(tls(), 0x84) = position;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *activePosition = field<u8>(tls(), 0x88);
        *requestedId = field<s32>(tls(), 0x8C);
        *homeMenuId = field<s32>(tls(), 0x90);
        *activeId = field<s32>(tls(), 0x94);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::sendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size)
{
    s32 v8;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcSendCaptureBufferInfo(info, size);
    nn::applet::closeSession();
    s32 v7 = ::svc<0x14, 0x1>(v8, sAptMutex);
    if ((s32)((u32)v7 >> 0x1F) != 0) nn::err::handleFailedResult(v7);
    return result;
}

// Waits for the answer to a message that was sent to the applet, and gives the handle that came with it.
s32 nn::applet::waitForResponse(s32 senderId, s32* handle)
{
    s32 receivedHandle;
    u32 parameterSize;
    s32 signal;
    s32 sender;
    s32 isAccepted;
    s32 receivedSenderId;
    s32 result;
    s32 receivedSignal = 0;
    s32 v = receivedSignal;
    do {
        receivedSenderId = v;
        s32 sInfiniteTimeoutLow2 = sInfiniteTimeoutLow;
        s32 sInfiniteTimeoutHigh2 = sInfiniteTimeoutHigh;
        receivedHandle = v;
        s32 callbackResult = 1;
        result = nn::applet::waitForParameter(&sender, &signal, NULL, 0, &parameterSize, &receivedHandle, sInfiniteTimeoutLow2, sInfiniteTimeoutHigh2);
        if ((s32)(s32)0xFBC00000 != result << 0x16) {
            if ((result >> 0x1F) + 1 != 0) {
                void* sReceiveCallback2 = sReceiveCallback;
                if (sReceiveCallback2) callbackResult = ((s32 (*)(s32, s32, s32, s32, s32, s32, s32, s32))sReceiveCallback2)((s32)sReceiveCallbackArg, sender, signal, 0, 0, parameterSize, receivedHandle, sInfiniteTimeoutHigh2);
            }
            receivedSenderId = sender;
            receivedSignal = signal;
            isAccepted = callbackResult;
            if (handle) *handle = receivedHandle;
        }
    } while ((s8)isAccepted == 0 || ((result >> 0x1F) + 1 != 0 && (receivedSignal != 3 || senderId != receivedSenderId)));
    return result;
}

// Works out where each picture starts for the formats of the screens, and the size of them all.
void nn::applet::CaptureBufferInfo::calculateOffsets()
{
    s32 lowerPixelSize = 0;
    switch (mLowerFormat) {
    case cFrameBufferFormat_Rgba8:
        lowerPixelSize = 4;
        break;
    case cFrameBufferFormat_Rgb8:
        lowerPixelSize = 3;
        break;
    case cFrameBufferFormat_Rgb565: case cFrameBufferFormat_Rgb5A1: case cFrameBufferFormat_Rgba4:
        lowerPixelSize = 2;
        break;
    default:
        break;
    }
    if ((u32)lowerPixelSize > 3) lowerPixelSize = 3;
    mLowerRightOffset = 0;
    mLowerLeftOffset = 0;
    FrameBufferFormat upperFormat = mUpperFormat;
    s32 lowerSize = lowerPixelSize * 0x14000;
    s32 upperPixelSize = 0;
    switch (upperFormat) {
    case cFrameBufferFormat_Rgba8:
        upperPixelSize = 4;
        break;
    case cFrameBufferFormat_Rgb8:
        upperPixelSize = 3;
        break;
    case cFrameBufferFormat_Rgb565: case cFrameBufferFormat_Rgb5A1: case cFrameBufferFormat_Rgba4:
        upperPixelSize = 2;
        break;
    default:
        break;
    }
    s32 v4 = (u32)upperPixelSize <= 3 ? upperPixelSize : 3;
    mUpperRightOffset = lowerSize;
    mUpperLeftOffset = lowerSize;
    s32 endOffset = lowerSize + v4 * 0x19000;
    if (mIs3D) {
        upperPixelSize = 0;
        switch (upperFormat) {
        case cFrameBufferFormat_Rgba8:
            upperPixelSize = 4;
            break;
        case cFrameBufferFormat_Rgb8:
            upperPixelSize = 3;
            break;
        case cFrameBufferFormat_Rgb565: case cFrameBufferFormat_Rgb5A1: case cFrameBufferFormat_Rgba4:
            upperPixelSize = 2;
            break;
        default:
            break;
        }
        s32 v6 = (u32)upperPixelSize <= 3 ? upperPixelSize : 3;
        mUpperRightOffset = endOffset;
        endOffset = endOffset + v6 * 0x19000;
    }
    if ((u32)upperPixelSize > 3) upperPixelSize = 3;
    mSize = endOffset + (upperPixelSize * 7 << 0xC);
}

// Asks every 10 ms whether the applet is there, until the time is up.
bool nn::applet::waitForRegistration(s32 appletId, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    u8 isRegistered;
    s32 startTickHigh;
    s32 v12;
    s32 tickHigh;
    s32 startTickLow = ::svc<0x28, 0x0>(startTickHigh);
    for (;;) {
        nn::applet::lockAndOpenSession();
        s32 result = nn::applet::ipcIsRegistered(appletId, &isRegistered);
        if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
        nn::applet::closeSession();
        s32 v11 = ::svc<0x14, 0x1>(v12, sAptMutex);
        if ((s32)((u32)v11 >> 0x1F) != 0) nn::err::handleFailedResult(v11);
        if (isRegistered != 0) return true;
        s32 sNoWaitLow2 = sNoWaitLow;
        if (timeoutHigh == sNoWaitHigh && timeoutLow == sNoWaitLow2) break;
        s32 sInfiniteTimeoutLow2 = sInfiniteTimeoutLow;
        if (timeoutHigh != sInfiniteTimeoutHigh || timeoutLow != sInfiniteTimeoutLow2) {
            s32 tickLow = ::svc<0x28, 0x0>(tickHigh);
            s32 v17 = tickHigh - startTickHigh - (((u32)tickLow >= (u32)startTickLow) ^ 1);
            s32 v18 = (s32)(((s64)((u64)(u32)(tickLow - startTickLow) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v19 = (s32)((s64)((u64)(u32)3 * (u32)(tickLow - startTickLow)));
            s32 v20 = (s32)((s64)((u64)(u32)v17 * (u32)(s32)(s32)0xBAD34AEE));
            s32 elapsedHigh = v17 * 0 + ((v17 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v17 * (u32)(s32)(s32)0xBAD34AEE)) >> 32)) + ((s16)3 * (s16)0 + ((tickLow - startTickLow) * 0 + (s32)(((s64)((u64)(u32)3 * (u32)(tickLow - startTickLow))) >> 32))) + ((u32)(v20 + v19) < (u32)v19) + (s32)((s64)v17 * 3) + ((u32)(v20 + v19) < (u32)0) + ((u32)(v20 + v19 + v18) < (u32)v18);
            s32 elapsedLow = v20 + v19 + v18;
            if (timeoutHigh - elapsedHigh - (((u32)timeoutLow >= (u32)elapsedLow) ^ 1) < 0) break;
        }
        nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
    return false;
}

void nn::applet::getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* info)
{
    nn::applet::DisplayCaptureInfo displayCaptureInfo;
    if (!info) return;
    nn::gxlow::getDisplayCaptureInfo(&displayCaptureInfo);
    info->mUpperLeftAddress = displayCaptureInfo.mUpperLeftAddress;
    info->mUpperRightAddress = displayCaptureInfo.mUpperRightAddress;
    info->mLowerLeftAddress = displayCaptureInfo.mLowerLeftAddress;
    info->mLowerRightAddress = displayCaptureInfo.mLowerRightAddress;
    info->mUpperFormat = displayCaptureInfo.mUpperFormat;
    info->mLowerFormat = displayCaptureInfo.mLowerFormat;
    info->mUpperStride = displayCaptureInfo.mUpperStride;
    info->mLowerStride = displayCaptureInfo.mLowerStride;
}

// Hands the screens over, starts the applet and ends this process if it is a system applet itself.
s32 nn::applet::startSystemApplet(s32 appletId, void* parameter, s32 parameterSize, s32 handle)
{
    s32 b24;
    s32 v22;
    s32 v23;
    b24 = handle;
    s32 sAppletAttributes2 = sAppletAttributes;
    s32 appletType = sAppletAttributes2 & 7;
    if ((sAppletAttributes2 & 7) != 0) {
        if (appletType != 2) return (s32)(s32)0xC8A0CC04;
    } else if (appletType != 2) {
        if ((sAppletAttributes2 & 7) != 0) goto L29;
        sIsVramSystemAreaSaved = true;
        nn::gxlow::saveVramSystemArea();
        if (nn::dsp::isComponentLoaded()) {
            nn::dsp::sleepForApplet();
            sIsDspSleepingForApplet = true;
        }
        nn::applet::releaseGraphicsRight();
        nn::cam::suspend();
        goto L29;
    }
    nn::applet::releaseGraphicsRight();
L29:;
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    sSystemAppletHandle = &b24;
    sSystemAppletId = appletId;
    sSystemAppletParameter = parameter;
    sSystemAppletParameterSize = parameterSize;
    s32 startResult = nn::applet::callWithSession((void*)&nn::applet::startSystemAppletImpl, appletType, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    s32 result = startResult;
    sSystemAppletHandle = NULL;
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    if ((s32)((u32)startResult >> 0x1F) != 0) nn::err::throwFatalResult(startResult);
    sIsAppletActive = false;
    if ((sAppletAttributes & 7) == 0) result = nn::applet::sendScreensToSystemApplet(appletId);
    if ((sAppletAttributes & 7) == 2) v22 = ::svc<0x3, 0x0>(v23);
    return result;
}

s32 nn::applet::prepareToStartSystemApplet(s32 appletId)
{
    nn::applet::cancelLibraryApplet(false, NULL);
    sTransitionState = 5;
    s32 wasSleepEnabled = nn::applet::isSleepEnabled();
    if (wasSleepEnabled != 0) nn::applet::disableSleep(true);
    sSystemAppletId = appletId;
    s32 result = nn::applet::callWithSession((void*)&nn::applet::prepareToStartSystemAppletImpl, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    if (wasSleepEnabled == 0) {
        if (nn::applet::isSleepEnabled()) nn::applet::disableSleep(true);
    } else if (!nn::applet::isSleepEnabled()) {
        nn::applet::enableSleep(true);
    }
    if ((sAppletAttributes & 7) == 0 && (result & 0x3FF) == 0x3FC) result = 0;
    return result;
}

s32 nn::applet::jumpToHomeMenu(void* parameter, s32 parameterSize, s32 handle)
{
    s32 activeId;
    s32 receivedHomeMenuId;
    s32 requestedId;
    u8 b34;
    s32 v10;
    s32 v22;
    s32 v44;
    nn::applet::lockAndOpenSession();
    s32 v3 = nn::applet::ipcGetAppletManInfo(-1, &b34, &requestedId, &receivedHomeMenuId, &activeId);
    if ((s32)((u32)v3 >> 0x1F) != 0) nn::applet::handleFailedResult(v3);
    nn::applet::closeSession();
    s32 v9 = ::svc<0x14, 0x1>(v10, sAptMutex);
    if ((s32)((u32)v9 >> 0x1F) != 0) nn::err::handleFailedResult(v9);
    s32 homeMenuId = receivedHomeMenuId;
    if ((sAppletAttributes & 7) == 0) {
        for (;;) {
            nn::applet::lockAndOpenSession();
            s32 v15 = nn::applet::ipcIsRegistered(homeMenuId, &b34);
            if ((s32)((u32)v15 >> 0x1F) != 0) nn::applet::handleFailedResult(v15);
            nn::applet::closeSession();
            s32 v21 = ::svc<0x14, 0x1>(v22, sAptMutex);
            if ((s32)((u32)v21 >> 0x1F) != 0) nn::err::handleFailedResult(v21);
            if (b34 != 0) break;
            nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
        }
        sIsVramSystemAreaSaved = true;
        nn::gxlow::saveVramSystemArea();
        nn::applet::sendScreensToSystemApplet(homeMenuId);
    }
    if (nn::dsp::isComponentLoaded()) {
        nn::dsp::sleepForApplet();
        sIsDspSleepingForApplet = true;
    }
    nn::applet::releaseGraphicsRight();
    nn::cam::suspend();
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcJumpToHomeMenu(parameter, parameterSize, handle);
    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    s32 v43 = ::svc<0x14, 0x1>(v44, sAptMutex);
    if ((s32)((u32)v43 >> 0x1F) != 0) nn::err::handleFailedResult(v43);
    sIsAppletActive = false;
    return result;
}

void nn::applet::prepareToJumpToHomeMenu()
{
    sTransitionState = 0xE;
    nn::applet::callWithSession((void*)&nn::applet::prepareToJumpToHomeMenuImpl, 0xE, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
}

void nn::applet::getAppletManInfo(s32 position, u8* activePosition, s32* requestedId, s32* homeMenuId, s32* activeId)
{
    s32 currentActiveId;
    s32 currentHomeMenuId;
    s32 currentRequestedId;
    u8 currentActivePosition;
    s32 v8;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcGetAppletManInfo(position, &currentActivePosition, &currentRequestedId, &currentHomeMenuId, &currentActiveId);
    nn::applet::closeSession();
    s32 v7 = ::svc<0x14, 0x1>(v8, sAptMutex);
    if ((s32)((u32)v7 >> 0x1F) != 0) nn::err::handleFailedResult(v7);
    if ((result >> 0x1F) + 1 != 0) {
        if (activePosition) *activePosition = currentActivePosition;
        if (requestedId) *requestedId = currentRequestedId;
        if (homeMenuId) *homeMenuId = currentHomeMenuId;
        if (activeId) *activeId = currentActiveId;
    }
}
