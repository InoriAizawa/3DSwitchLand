#include "Library/Nn/Startup.hpp"

#include "Library/Effect/CommandListPatch.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Save/SaveDataSequenceFormat.hpp"
#include "Library/Save/SaveDataSequenceRead.hpp"
#include "Library/Save/SaveDataSequenceWrite.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/Decompressor.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/MainFileDeviceTypes.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/ResourceMgrDisposer.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A20E0;
extern s32 data_003A2744;
extern s32 data_003A2748;
extern u8 data_003D95BC[];
extern u8 data_003D9910[];
extern u8 data_003E2400;
extern void* sCloseCallback0;
extern void* sCloseCallback1;
extern void* sCloseCallbackArg0;
extern void* sCloseCallbackArg1;

al::SaveDataDirector::SaveDataDirector(u32 workBufferSize, s32 threadPriority)
{
    al::FunctorBase functorBase;
    mSequence = NULL;
    mFormatSequence = NULL;
    mReadSequence = NULL;
    mWriteSequence = NULL;
    mIsInvalid = false;
    mWorkBufferSize = 0;
    mWorkBuffer = NULL;
    mThread = NULL;
    mResult = (s32)(s32)0xE7E3FFFF;
    mFormatSequence = new al::SaveDataSequenceFormat();
    mReadSequence = new al::SaveDataSequenceRead();
    mWriteSequence = new al::SaveDataSequenceWrite();
    if ((s32)((s32)workBufferSize + 0xC) > 0) {
        void* workBuffer = allocFromHeap((s32)workBufferSize + 0xC, NULL, 4);
        if (workBuffer) {
            mWorkBuffer = (u8*)workBuffer;
            mWorkBufferSize = (s32)workBufferSize + 0xC;
        }
    }
    void* thread = operator new(16);
    if (!thread) {
        mThread = (al::AsyncFunctorThread*)thread;
    } else {
        s32 v9 = data_003A2748;
        functorBase.mFunction = data_003A2744;
        functorBase.mFunctionAdjustment = v9;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5E8C;
        functorBase.mObject = this;
        new (thread) al::AsyncFunctorThread("\203\132\201\133\203\165\203\146\201\133\203\136\203\130\203\214\203\142\203\150" /* セーブデータスレッド */, functorBase, threadPriority);
        mThread = (al::AsyncFunctorThread*)thread;
    }
}

al::CommandListPatcher::CommandListPatcher(s32 maxPatchNum)
{
    mPatches = NULL;
    mMaxPatchNum = maxPatchNum;
    mPatchNum = 0;
    mFlushStart = NULL;
    mFlushEnd = NULL;
    mIsPatching = true;
    mIsPatchingNext = true;
    mPatches = (al::CommandListPatch*)operator new[](maxPatchNum * 0xC);
}

void nn::os::callFunction(void* function)
{
    ((void (*)())function)();
}

u8 nn::cfg::getLanguage(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 b8[1];
    field<s32>(b8, 0x0) = a3;
    field<s32>(b8, 0x0) = data_003A20E0;
    s32 v = nn::cfg::ipcGetConfigInfoBlk2(b8, 1, 0xA0002);
    if ((s32)((u32)v >> 0x1F) != 0) nn::err::throwFatalResult(v);
    return field<u8>(b8, 0x0);
}

// Empty: what follows when the network daemons could not be suspended.
void func_001029E0()
{

}

void nn::srv::notificationThread()
{
    u32 b1c;
    s32 signaledIndex;
    nn::Handle handle;
    for (;;) {
        s32 sSrvNotificationSemaphore2 = sSrvNotificationSemaphore;
        b1c = -1;
        handle.mValue = sSrvNotificationSemaphore2;
        s32 waitResult = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, b1c);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
        s32 result = nn::srv::receiveNotification(&b1c);
        if ((result & (s32)0x80000000) >= 0) {
            nn::srv::NotificationHandlerLink* sSrvNotificationHandlers2 = sSrvNotificationHandlers;
            s32 v7 = b1c;
            s32 handler = (s32)(sSrvNotificationHandlers2 ? (u8*)sSrvNotificationHandlers2 + -0x4 : (u8*)sSrvNotificationHandlers2);
            if (handler != 0) {
                while (field<s32>(handler, 0xC) != v7) {
                    s32 handlerNode = handler != 0 ? handler + 4 : handler;
                    s32 lastHandler = (s32)sSrvNotificationHandlers2;
                    if (sSrvNotificationHandlers2) {
                        lastHandler = (s32)sSrvNotificationHandlers2->mPrev;
                        if (lastHandler != 0) lastHandler -= 4;
                    }
                    if (lastHandler == handler) {
                        handler = 0;
                    } else {
                        handler = field<s32>(handlerNode, 0x4);
                        if (handler != 0) handler -= 4;
                    }
                    if (handler == 0) break;
                }
            }
            if (handler == 0) {
                result = 0;
            } else {
                vcall<void>(handler, 0x0, v7);
                result = 0;
            }
        }
        if ((s32)((u32)result >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(result, "", 0, "");
            nn::dbg::Break(0);
        }
    }
}

s32 nn::srv::ipcRegisterClient()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10002;
    field<s32>(tls(), 0x84) = 32;
    s32 v = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::srv::ipcEnableNotification(nn::Handle* semaphore)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20000;
    s32 v = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((v & (s32)0x80000000) >= 0) {
        semaphore->mValue = field<s32>(tls(), 0x8C);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

void nn::gxlow::setVramShared()
{
    sIsVramShared = true;
}

void nn::applet::callCloseCallbacks()
{
    void* sCloseCallback02 = sCloseCallback0;
    if (sCloseCallback02) ((void (*)(s32))sCloseCallback02)((s32)sCloseCallbackArg0);
    void* sCloseCallback12 = sCloseCallback1;
    if (!sCloseCallback12) return;
    ((void (*)(s32))sCloseCallback12)((s32)sCloseCallbackArg1);
}

void nn::applet::clearCallbacks()
{
    nn::applet::setMessageCallback((void*)&nn::applet::handleMessage, NULL);
    sHomeButtonCallback = NULL;
    sHomeButtonCallbackArg = NULL;
    sRequestCallback = NULL;
    sRequestCallbackArg = NULL;
    sMessageCommandCallback = NULL;
    sMessageCommandCallbackArg = NULL;
    sDspSleepCallback = NULL;
    sDspSleepCallbackArg = NULL;
    sDspWakeUpCallback = NULL;
    sDspWakeUpCallbackArg = NULL;
    sSleepQueryCallback = NULL;
    sSleepQueryCallbackArg = NULL;
    sSleepCanceledCallback = NULL;
    sSleepCanceledCallbackArg = NULL;
    sSleepAcceptedCallback = NULL;
    sSleepAcceptedCallbackArg = NULL;
    sAwakeCallback = NULL;
    sAwakeCallbackArg = NULL;
    sShutdownCallback = NULL;
    sShutdownCallbackArg = NULL;
    sPowerButtonCallback = NULL;
    sPowerButtonCallbackArg = NULL;
    sLeaveCallback = NULL;
    sLeaveCallbackArg = NULL;
    sCloseRequestCallback = NULL;
    sCloseRequestCallbackArg = NULL;
    sReceiveCallback = NULL;
    sReceiveCallbackArg = NULL;
}

// The applet thread: takes HOME, sleep, shutdown and power button notifications and tells the main thread about them.
void nn::applet::notificationThread()
{
    s32 notification[1];
    s32 b30;
    s32 events[3];
    s32 v39;
    s32 v43;
    s32 v10;
    s32 v20;
    void* sAptMessageCallback2;
    s32 sleepState;
    void* sAptMessageCallback3;
    s32 sleepResult;
    s32 v40;
    s32 v65;
    s32 v58;
    s32 v54;
    s32 v47;
    constructArray(events, (void*)&constructWord, 4, 3);
    field<s32>(events, 0x0) = sAptNotificationEvent;
    field<s32>(events, 0x4) = sAptParameterEvent;
    field<s32>(events, 0x8) = sAptThreadExitEvent;
    if (!sIsAptThreadExiting) {
        for (;;) {
            field<s32>(notification, 0x0) = -1;
            s32 waitResult = nn::svc::WaitSynchronizationN(&b30, (nn::Handle*)events, 3, false, -1, field<s32>(notification, 0x0));
            if ((s32)((u32)waitResult >> 0x1F) != 0) nn::applet::handleFailedResult(waitResult);
            if (sIsAptThreadExiting) break;
            s32 v6 = b30;
            if (v6 != 2) {
                if (v6 != 1) {
                    if (v6 != 0) continue;
                    bool v7 = sAptParameterReceivedEvent.tryWait();
                    if (!v7) {
                        s32 clearResult = ::svc<0x19, 0x1>(v10, sAptNotificationEvent);
                        if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailedResult(clearResult);
                        nn::applet::lockAndOpenSession();
                        s32 inquireResult = nn::applet::ipcInquireNotification(sAppletId, (u8*)notification);
                        nn::applet::closeSession();
                        s32 unlockResult = ::svc<0x14, 0x1>(v20, sAptMutex);
                        if ((s32)((u32)unlockResult >> 0x1F) != 0) nn::err::handleFailedResult(unlockResult);
                        if ((inquireResult >> 0x1F) + 1 == 0) goto LF5;
                        switch (field<u8>(notification, 0x0)) {
                        case 1: case 2:
                            if (sHomeButtonState == 0) {
                                s32 homeButtonState = field<u8>(notification, 0x0);
                                if (homeButtonState != 1) homeButtonState = 2;
                                sHomeButtonState = homeButtonState;
                            }
                            sAptMessageCallback2 = sAptMessageCallback;
                            if (sAptMessageCallback2 && ((s32 (*)(s32))sAptMessageCallback2)((s32)sAptMessageCallbackArg) == 0) goto LF5;
                            sPendingAptCommand = field<u8>(notification, 0x0) != 1 ? 7 : 6;
                            sAptParameterReceivedEvent.signal();
                            goto LF5;
                        case 3: case 4: case 5: case 6:
                            sleepState = field<u8>(notification, 0x0);
                            if (sleepState == 3) {
                                sleepState = 1;
                            } else if (sleepState != 4) {
                                if (sleepState == 5) {
                                    sleepState = 2;
                                } else {
                                    if (sleepState != 6) goto LC4;
                                    sleepState = 3;
                                }
                            }
                            sSleepNotificationState = sleepState;
                        LC4:;
                            sAptMessageCallback3 = sAptMessageCallback;
                            if (!sAptMessageCallback3) goto LF5;
                            break;
                        case 7:
                            sIsShutdownNotified = true;
                            data_003E2400 = 1;
                            sIsExpectedToCloseApplication = true;
                            sAptMessageCallback3 = sAptMessageCallback;
                            if (!sAptMessageCallback3) goto LF5;
                            break;
                        case 8:
                            sIsPowerButtonNotified = true;
                            sIsPowerButtonPressed = true;
                            sAptMessageCallback3 = sAptMessageCallback;
                            if (!sAptMessageCallback3) goto LF5;
                            break;
                        case 9:
                            sIsPowerButtonPressed = false;
                            goto LF5;
                        case 10:
                            nn::applet::lockAndOpenSession();
                            sleepResult = nn::applet::ipcSleepSystem(0, 64);
                            if ((s32)((u32)sleepResult >> 0x1F) != 0) nn::applet::handleFailedResult(sleepResult);
                            nn::applet::closeSession();
                            v39 = ::svc<0x14, 0x1>(v40, sAptMutex);
                            if ((s32)((u32)v39 >> 0x1F) == 0) goto LF5;
                            goto LEB;
                        case 11:
                            sIsExpectedToCloseApplication = true;
                            goto LF5;
                        case 0: default:
                            nn::dbg::breakAsPanic();
                            goto LF5;
                        }
                        ((void (*)(s32))sAptMessageCallback3)((s32)sAptMessageCallbackArg);
                        goto LF5;
                    }
                    nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
                    v39 = ::svc<0x18, 0x1>(v43, sAptNotificationEvent);
                    if ((s32)((u32)v39 >> 0x1F) == 0) goto LF5;
                } else {
                    bool v44 = sAptParameterReceivedEvent.tryWait();
                    if (!v44) {
                        s32 clearResult2 = ::svc<0x19, 0x1>(v47, sAptParameterEvent);
                        if ((s32)((u32)clearResult2 >> 0x1F) != 0) nn::err::handleFailedResult(clearResult2);
                        void* sAptMessageCallback4 = sAptMessageCallback;
                        if (sAptMessageCallback4 && ((s32 (*)(s32))sAptMessageCallback4)((s32)sAptMessageCallbackArg) == 0) goto LF5;
                        sAptParameterReceivedEvent.signal();
                        goto LF5;
                    }
                    nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
                    v39 = ::svc<0x18, 0x1>(v54, sAptParameterEvent);
                    if ((s32)((u32)v39 >> 0x1F) == 0) goto LF5;
                }
            } else {
                bool v55 = sAptParameterReceivedEvent.tryWait();
                if (!v55) {
                    s32 clearResult3 = ::svc<0x19, 0x1>(v58, sAptThreadExitEvent);
                    if ((s32)((u32)clearResult3 >> 0x1F) != 0) nn::err::handleFailedResult(clearResult3);
                    sPendingAptCommand = 0xC;
                    sAptParameterReceivedEvent.signal();
                    goto LF5;
                }
                nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
                v39 = ::svc<0x18, 0x1>(v65, sAptThreadExitEvent);
                if ((s32)((u32)v39 >> 0x1F) == 0) goto LF5;
            }
        LEB:;
            nn::err::handleFailedResult(v39);
        LF5:;
            if (sIsAptThreadExiting) break;
        }
    }
}

void nn::applet::prepareToCloseApplicationThread()
{
    nn::applet::ipcPrepareToCloseApplication(sCancelsPreload);
}

void nn::applet::closeApplicationThread()
{
    nn::applet::ipcCloseApplication(sCloseParameter, sCloseParameterSize, *sCloseHandle);
}

s32 nn::applet::ipcInitialize(s32 appletId, s32 attributes, nn::Handle* notificationEvent, nn::Handle* parameterEvent)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x88) = attributes;
    field<s32>(tls(), 0x80) = 0x20080;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) {
        notificationEvent->mValue = field<s32>(tls(), 0x8C);
        parameterEvent->mValue = field<s32>(tls(), 0x90);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::applet::ipcGetLockHandle(nn::Handle* mutex, s32 attributes, s32* newAttributes, s32* powerButtonState)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10040;
    field<s32>(tls(), 0x84) = attributes;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) {
        *newAttributes = field<s32>(tls(), 0x88);
        *powerButtonState = field<s32>(tls(), 0x8C);
        mutex->mValue = field<s32>(tls(), 0x94);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::applet::ipcEnable(s32 attributes)
{
    s32 v2;
    field<s32>(tls(), 0x84) = attributes;
    field<s32>(tls(), 0x80) = 0x30040;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

sead::ResourceMgr* sead::ResourceMgr::createInstance(sead::Heap* heap)
{
    sead::ResourceMgr* resourceMgr;
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) {
        resourceMgr = sResourceMgr2;
    } else {
        resourceMgr = (sead::ResourceMgr*)allocFromHeap(0x44, heap, 4);
        sead::ResourceMgr* resourceMgr2 = resourceMgr;
        if (!resourceMgr2) {
            sResourceMgrDisposer = (sead::ResourceMgrDisposer*)resourceMgr2;
        } else {
            new (resourceMgr) sead::IDisposer();
            field<s32>(resourceMgr, 0x0) = (s32)data_003D95BC;
            sResourceMgrDisposer = (sead::ResourceMgrDisposer*)resourceMgr;
            new (resourceMgr2) sead::ResourceMgr();
            resourceMgr = resourceMgr2;
        }
        sResourceMgr = resourceMgr;
    }
    return resourceMgr;
}

void sead::ResourceMgr::registerDecompressor(sead::Decompressor* decompressor, const sead::SafeString& extension)
{
    bool v = extension.isEqual(sEmptyString);
    if (!v) decompressor->mExtension.copy(extension);
    sead::ListNode* listNode = decompressor ? &decompressor->mListNode : NULL;
    s32 v2 = field<s32>(listNode, 0xC);
    if (v2 != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(v2, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mDecompressors;
    mDecompressors.mStartEnd.insertFront(listNode);
    mDecompressors.mCount++;
}

sead::FileDeviceMgr* sead::FileDeviceMgr::createInstance(sead::Heap* heap)
{
    if (!sFileDeviceMgr) {
        void* memory = allocFromHeap(0x28, heap, 4);
        void* fileDeviceMgr = memory;
        if (!fileDeviceMgr) {
            sFileDeviceMgrDisposer = (sead::FileDeviceMgr*)fileDeviceMgr;
            fileDeviceMgr = NULL;
        } else {
            new (memory) sead::IDisposer();
            field<s32>(memory, 0x0) = (s32)data_003D9910;
            sFileDeviceMgrDisposer = (sead::FileDeviceMgr*)memory;
            field<s32>(fileDeviceMgr, 0x14) = (s32)((u8*)fileDeviceMgr + 0x10);
            field<s32>(fileDeviceMgr, 0x18) = 0;
            field<s32>(fileDeviceMgr, 0x10) = (s32)((u8*)fileDeviceMgr + 0x10);
            field<s32>(fileDeviceMgr, 0x1C) = 0;
            field<s32>(fileDeviceMgr, 0x20) = 0;
            sead::HeapMgr* sHeapMgr2 = sHeapMgr;
            if (sHeapMgr2) {
                sead::Heap* heap2 = sHeapMgr2->findContainHeap(fileDeviceMgr);
                nn::fs::Initialize();
                s32 romMemorySize = nn::fs::getRomRequiredMemorySize(16, 16, true);
                void* romMemory = allocFromHeap(romMemorySize, heap2, 4);
                field<s32>(fileDeviceMgr, 0x24) = (s32)romMemory;
                nn::fs::mountRom(16, 16, romMemory, romMemorySize, true);
                void* mainFileDevice = newFromHeap(0x54, heap2, 4);
                if (mainFileDevice) new (mainFileDevice) sead::MainFileDevice(heap2);
                field<s32>(fileDeviceMgr, 0x20) = (s32)mainFileDevice;
                ((sead::FileDeviceMgr*)fileDeviceMgr)->mount((sead::FileDevice*)mainFileDevice, sEmptyString);
                field<s32>(fileDeviceMgr, 0x1C) = field<s32>(fileDeviceMgr, 0x20);
            }
        }
        sFileDeviceMgr = (sead::FileDeviceMgr*)fileDeviceMgr;
    }
    return sFileDeviceMgr;
}
