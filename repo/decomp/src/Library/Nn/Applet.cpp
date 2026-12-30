#include "Library/Nn/Applet.hpp"

#include "Library/Execute/CommandListCacheWorkUse.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "Types.hpp"

extern u8 data_003EF008[];
extern u8 data_003F942C[];
extern u8 data_00420080[];

al::CommandListCacheWork::CommandListCacheWork()
{
    mCommandList = 0;
    mBufferOffset = 0;
    mBufferSize = 0;
    mRequestIndex = 0;
    mRequestNum = 0;
    mBufferTop = 0;
}

al::CommandListSection::CommandListSection()
{
    mCommandList = 0;
    mBufferStart = 0;
    mBufferSize = 0;
    mRequestStart = 0;
    mRequestNum = 0;
    mBufferTop = 0;
}

s32 nn::fs::Initialize()
{
    s32 sFsUserSession2 = sFsUserSession;
    if (sFsUserSession2 != 0) return sFsUserSession2;
    s32 result = nn::srv::initialize();
    if (result != 0x8A067F9 && (s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    s32 serviceResult = nn::srv::GetServiceHandle((nn::Handle*)&sFsUserSession, "fs:USER", strlen("fs:USER"), 0);
    if ((s32)((u32)serviceResult >> 0x1F) != 0) nn::err::throwFatalResult(serviceResult);
    nn::fs::setSession(sFsUserSession);
    data_003EF010 = (s32)data_003EF008;
    nn::fs::setFileServer((s32*)&data_003EF010);
    return (s32)&data_003EF010;
}

s32 nn::fs::getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool usesCache)
{
    s32 header[10]; // the size of the header, then the offset and the size of each of the four tables
    s32 session;
    s32 b3c[4];
    s32 b2c;
    s32 b28;
    s32 fileHandle;
    s32 v7;
    s32 requiredSize;
    s32 v16;
    fileHandle = 0;
    b2c = (s32)&b2c;
    b28 = 1;
    field<s32>(b3c, 0x0) = 0;
    field<s32>(b3c, 0x4) = 0;
    field<s32>(b3c, 0xC) = 1;
    field<s32>(b3c, 0x8) = 0;
    session = sFsSession;
    s32 result = nn::fs::ipcOpenFileDirectly(&session, &fileHandle, 0, 3, 1, (void*)b2c, 1, 2, b3c, 0xC, 1, 0);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    s32 fileHandle2 = fileHandle;
    void* file = sServerFileHeap.alloc();
    if (file) {
        field<s32>(file, 0x0) = (s32)data_003D7D8C;
        field<s32>(file, 0x4) = fileHandle2;
    }
    if (!file) {
        s32 v6 = ::svc<0x23, 0x1>(v7, fileHandle);
        nn::err::throwFatalResult((s32)(s32)0xF96047A2);
    }
    s32 v10 = 0;
    if (usesCache) {
        s32 v12 = vcall<s32>(file, 0x0, (s32)&b28, 0, 0, (s32)header, 0x28) & (s32)0x80000000;
        s32 v13 = 0;
        requiredSize = -1;
        if (v12 >= v13) {
            v12 = b28;
            v13 = 0x28;
        }
        v10 = v12 != v13 ? requiredSize : header[2] + header[4] + header[6] + header[8];
        if (v10 < 0) goto L5E;
    }
    requiredSize = (maxFile << 4) + maxDirectory * 0x14 + v10;
L5E:;
    if (requiredSize <= 0) {
        s32 v15 = ::svc<0x23, 0x1>(v16, fileHandle);
        nn::err::throwFatalResult((s32)(s32)0xF96047A2);
    }
    vcall<void>(file, 0x20);
    return requiredSize;
}

s32 nn::fs::mountRom(s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache)
{
    nn::fs::RomFsArchive* archive;
    s32 result = nn::fs::openRomArchive(&archive, maxFile, maxDirectory, buffer, bufferSize, usesCache);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    s32 registerResult = nn::fs::registerArchive("rom:", archive);
    if ((registerResult & (s32)0x80000000) < 0) {
        s32 archive2 = (s32)archive;
        vcall<void>(archive2, 0x28);
        if ((s32)((u32)registerResult >> 0x1F) != 0) nn::err::throwFatalResult(registerResult);
    }
    return 0;
}

void abortWith(s32 code)
{
    abort();
}

s32 nn::ndm::overrideDefaultDaemons(u32 daemonMask)
{
    s32 v2;
    field<s32>(tls(), 0x84) = daemonMask;
    field<s32>(tls(), 0x80) = 0x140040;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::srv::receiveNotification(u32* notificationId)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0000;
    s32 result = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((result & (s32)0x80000000) >= 0) {
        *notificationId = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

void constructWord(s32* word)
{
    *word = 0;
}

s32 nn::applet::getTransitionState()
{
    return sTransitionState;
}

void nn::applet::setTransitionState(s32 state)
{
    sTransitionState = state;
}

s32 nn::applet::handleMessage()
{
    s32 replyHandle;
    s32 handle;
    u32 readSize;
    s32 command;
    s32 senderId;
    s32 replyState;
    s32 v49;
    s32 v36;
    s32 v37;
    s32 hasNoMessage = 1;
    s32 homeButtonState = nn::applet::getHomeButtonState();
    bool v3 = nn::applet::isShutdownNotified();
    if (v3) {
        void* sShutdownCallback2 = sShutdownCallback;
        if (sShutdownCallback2) ((void (*)(s32))sShutdownCallback2)((s32)sShutdownCallbackArg);
        nn::applet::clearShutdownNotified();
    }
    bool v8 = nn::applet::isExpectedToCloseApplication();
    if (!v8) {
        s32 v9 = homeButtonState;
        s32 v10 = 1;
        if (v9 != v10) {
            v9 = homeButtonState;
            v10 = 2;
        }
        if (v9 != v10) {
            s32 pendingSleepState = nn::applet::getSleepNotificationState();
            if (pendingSleepState == 0) {
                bool v12 = nn::applet::isPowerButtonNotified();
                if (!v12) {
                    handle = 0;
                    hasNoMessage = 1;
                    s32 result = nn::applet::glanceParameter(&senderId, &command, (void*)data_003F942C, 0x1000, &readSize, &handle);
                    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
                    s32 command2 = command;
                    if (command2 == 2) {
                        s32 readSize2 = readSize;
                        replyHandle = 0;
                        void* sRequestCallback2 = sRequestCallback;
                        s32 v17 = (u32)readSize2 >= 32 ? (s32&)data_003F942C : 0;
                        s32 senderId2 = senderId;
                        hasNoMessage = 0;
                        if (sRequestCallback2) ((void (*)(s32, s32, s32))sRequestCallback2)((s32)sRequestCallbackArg, v17, (s32)&replyHandle);
                        nn::applet::cancelParameter(true, senderId2, false, 0);
                        nn::applet::sendParameter(senderId2, 3, NULL, 0, replyHandle, (s32)&handle, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
                    } else if (command2 == 5) {
                        s32 senderId3 = senderId;
                        s32 handle2 = handle;
                        s32 readSize3 = readSize;
                        nn::applet::cancelParameter(true, senderId3, false, 0);
                        void* sMessageCommandCallback2 = sMessageCommandCallback;
                        if (sMessageCommandCallback2) ((void (*)(s32, s32, s32, s32, s32, s32))sMessageCommandCallback2)((s32)sMessageCommandCallbackArg, senderId3, (s32)data_003F942C, readSize3, handle2, (s32)&handle);
                        hasNoMessage = 0;
                    } else if (command2 == 8) {
                        void* sDspSleepCallback2 = sDspSleepCallback;
                        if (sDspSleepCallback2) ((void (*)(s32))sDspSleepCallback2)((s32)sDspSleepCallbackArg);
                        nn::applet::setDspActive(false);
                        hasNoMessage = 0;
                    } else if (command2 == 9) {
                        nn::applet::setDspActive(true);
                        void* sDspWakeUpCallback2 = sDspWakeUpCallback;
                        if (sDspWakeUpCallback2) ((void (*)(s32))sDspWakeUpCallback2)((s32)sDspWakeUpCallbackArg);
                        hasNoMessage = 0;
                    }
                    s32 handle3 = handle;
                    if (handle3 != 0) v36 = ::svc<0x23, 0x1>(v37, handle3);
                } else {
                    void* sPowerButtonCallback2 = sPowerButtonCallback;
                    if (sPowerButtonCallback2) ((void (*)(s32))sPowerButtonCallback2)((s32)sPowerButtonCallbackArg);
                    nn::applet::clearPowerButtonNotified();
                }
            } else {
                s32 sleepState = nn::applet::getSleepNotificationState();
                if (sleepState == 1) {
                    s32 sleepReply = 0;
                    bool v44 = nn::applet::isExpectedToCloseApplication();
                    if (!v44 && !nn::applet::isOrderedToClose()) {
                        void* sSleepQueryCallback2 = sSleepQueryCallback;
                        if (sSleepQueryCallback2) sleepReply = ((s32 (*)(s32))sSleepQueryCallback2)((s32)sSleepQueryCallbackArg);
                        if (!sIsSleepEnabled && nn::applet::isActive()) sleepReply = 0;
                    }
                    if (sleepReply == 0) {
                        replyState = 3;
                    } else {
                        if (sleepReply != 1) {
                            if (sleepReply != 2) goto L89;
                            v49 = 1;
                            goto L88;
                        }
                        replyState = 2;
                    }
                    sSleepReplyState = replyState;
                    nn::applet::sendSleepQueryReply(sleepReply);
                    goto L89;
                }
                if (sleepState == 2) {
                    nn::applet::handleSleepAccepted();
                    goto L89;
                }
                if (sleepState != 3) {
                    if (sleepState != 4 || !sSleepCanceledCallback || nn::applet::isExpectedToCloseApplication() || nn::applet::isOrderedToClose()) goto L89;
                    ((void (*)(s32))sSleepCanceledCallback)((s32)sSleepCanceledCallbackArg);
                    goto L89;
                }
                nn::dsp::wakeUpIfPending();
                if (sAwakeCallback && !nn::applet::isExpectedToCloseApplication() && !nn::applet::isOrderedToClose()) ((void (*)(s32))sAwakeCallback)((s32)sAwakeCallbackArg);
                v49 = 5;
            L88:;
                sSleepReplyState = v49;
            L89:;
                nn::applet::clearSleepNotificationState();
                hasNoMessage = 0;
            }
        } else {
            s32 isApplicationActive = nn::applet::isActive();
            s32 v61 = nn::applet::getHomeButtonState();
            nn::applet::clearHomeButtonState();
            void* sHomeButtonCallback2 = sHomeButtonCallback;
            if ((!sHomeButtonCallback2 || ((s32 (*)(s32, s32, s32))sHomeButtonCallback2)((s32)sHomeButtonCallbackArg, isApplicationActive, v61) != 0) && isApplicationActive != 0 && sPendingHomeButtonState == 0) sPendingHomeButtonState = v61;
            hasNoMessage = 0;
        }
    } else {
        void* sCloseRequestCallback2 = sCloseRequestCallback;
        if (sCloseRequestCallback2) ((void (*)(s32))sCloseRequestCallback2)((s32)sCloseRequestCallbackArg);
    }
    return hasNoMessage;
}

void nn::applet::setOrderedToClose()
{
    sIsOrderedToClose = true;
}

void nn::applet::setInactive()
{
    sIsAppletActive = false;
}

void nn::applet::notifyToWait()
{
    s32 v10;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcNotifyToWait(sAppletId);
    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    s32 releaseResult = ::svc<0x14, 0x1>(v10, sAptMutex);
    if ((s32)((u32)releaseResult >> 0x1F) == 0) return;
    nn::err::handleFailedResult(releaseResult);
}

void nn::applet::lockTransition(s32 transition, bool isExclusive)
{
    s32 parameter[2];
    field<s32>(parameter, 0x0) = transition;
    field<u8>(parameter, 0x4) = isExclusive;
    nn::applet::callAppletUtility(5, parameter, 8, NULL, 0, NULL);
}

// Asks the GPU service to put back the part of the VRAM that was saved for a library applet.
s32 nn::applet::restoreVramSystemArea()
{
    if (!sIsVramSystemAreaSaved) return 0;
    sIsVramSystemAreaSaved = false;
    return nn::gxlow::restoreVramSystemArea();
}

void nn::applet::setMessageCallback(void* callback, void* arg)
{
    sAptMessageCallback = callback;
    sAptMessageCallbackArg = arg;
}

void nn::applet::cancelLibraryAppletImpl()
{
    nn::applet::ipcCancelLibraryApplet(sIsCancelForApplicationEnd);
}

s32 nn::applet::ipcSleepSystem(u32 timeLow, u32 timeHigh)
{
    s32 v2;
    field<s32>(tls(), 0x84) = timeLow;
    field<s32>(tls(), 0x88) = timeHigh;
    field<s32>(tls(), 0x80) = (s32)data_00420080;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcCloseApplication(void* parameter, u32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x84) = parameterSize;
    field<s32>(tls(), 0x88) = 0;
    field<s32>(tls(), 0x94) = (s32)parameter;
    field<s32>(tls(), 0x90) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x8C) = handle;
    field<s32>(tls(), 0x80) = 0x270044;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcInquireNotification(s32 appletId, u8* notification)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0xB0040;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *notification = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::ipcPrepareToCloseApplication(bool cancelsPreload)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x220040;
    field<u8>(tls(), 0x84) = cancelsPreload;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void nn::applet::setActive()
{
    sIsAppletActive = true;
}

sead::TaskHeapPolicy::TaskHeapPolicy()
{
    mParent = NULL;
    mSize = 0;
    mAdjustMargin = 0;
    mIsAdjusted = false;
    mIsBackward = false;
    mIsNotCreated = false;
}
