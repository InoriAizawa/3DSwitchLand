#include "Library/Nn/AppletIpc.hpp"

#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/Gxlow.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/S_0041D1B8.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003A277C;
extern u8 data_003B0000[];
extern u8 data_003E0080[];
extern bool sIsGxlowSrvInitialized;
extern const char* sGxlowServiceName;
extern s32 data_003E26A0;
extern s8 data_0041D225;

s32 nn::os::convertSvcToLibraryPriority(s32 priority)
{
    s32 priorityBase;
    if (priority >= 32) return priority - 32;
    if (priority < 0x18) {
        priorityBase = 0x6C8DA500;
    } else {
        priorityBase = 0x5109D500;
        priority -= 0x18;
    }
    return priority + priorityBase;
}

void nn::dsp::wakeUp()
{
    s32 result;
    sIsDspWakeUpPending = false;
    if (sIsDspSleeping) {
        void* sDspComponent2 = sDspComponent;
        s32 sDspComponentData2 = sDspComponentData;
        s32 sDspComponentSize2 = sDspComponentSize;
        u16 sDspProgramMask2 = sDspProgramMask;
        u16 sDspDataMask2 = sDspDataMask;
        if (!sDspComponent2 || sIsDspComponentLoaded) {
            result = (s32)(s32)0xC8A0A7FC;
        } else {
            result = nn::dsp::ipcLoadComponent((s32*)sDspComponent2, sDspComponentData2, sDspComponentSize2, sDspProgramMask2, sDspDataMask2, &sIsDspComponentLoaded);
        }
        if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
        for (s32 i = 0; i < 8; i++) {
            s32 sDspWakeUpCallbacks2 = sDspWakeUpCallbacks[i];
            if (sDspWakeUpCallbacks2 != 0) ((void (*)())sDspWakeUpCallbacks2)();
        }
        sIsDspSleeping = false;
    }
}

s32 nn::ipcSendParameterBlock(s32* session, void* parameter)
{
    s32 v3;
    field<s32>(tls(), 0x80) = 0x10800;
    memcpy((void*)(tls() + 0x84), parameter, 128);
    s32 result = ::svc<0x32, 0x1>(v3, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void fillWords(s32* begin, s32* end, s32 value)
{
    s32 bc;
    s32 b8[2];
    bc = (s32)begin;
    field<s32>(b8, 0x0) = (s32)end;
    field<s32>(b8, 0x4) = value;
    while (bc != field<s32>(b8, 0x0)) {
        s32 v = bc;
        bc = v + 4;
        field<s32>(v, 0x0) = value;
    }
}

// Milliseconds since 2000, from the time that the system keeps in the memory all programs share.
s64 nn::os::getSystemTimeInMilliseconds()
{
    nn::fnd::DateTime dateTime3;
    s32 b48[2];
    s32 b40[2];
    nn::fnd::DateTime dateTime2;
    nn::fnd::DateTime dateTime;
    s32 tickHigh;
    nn::fnd::DateTime::fromParameters(&dateTime, 0x7D0, 1, 1, 0, 0, 0, 0);
    u32 sSystemTimeOffsetLow2 = sSystemTimeOffsetLow;
    s32 v2 = field<s32>(&dateTime, 0x0);
    s32 v3 = (s32)((s64)((u64)(u32)0xF4240 * (u32)(v2 - sSystemTimeOffsetLow2)));
    s32 v4 = (field<s32>(&dateTime, 0x4) - sSystemTimeOffsetHigh - (((u32)v2 >= sSystemTimeOffsetLow2) ^ 1)) * 0xF4240 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)(v2 - sSystemTimeOffsetLow2))) >> 32);
    s32 v5 = (s32)(join(v3, v4) / join(0xF4240, 0));
    s32 v6 = (s32)((join(v3, v4) / join(0xF4240, 0)) >> 32);
    nn::fnd::DateTime::fromParameters(&dateTime3, 0x834, 1, 1, 0, 0, 0, 0);
    nn::fnd::DateTime::fromParameters(&dateTime2, 0x7D0, 1, 1, 0, 0, 0, 0);
    s32 v9 = field<s32>(&dateTime2, 0x0);
    s32 v10 = field<s32>(&dateTime3, 0x0);
    s32 v11 = (s32)((s64)((u64)(u32)0xF4240 * (u32)(v10 - v9)));
    s32 v12 = (field<s32>(&dateTime3, 0x4) - field<s32>(&dateTime2, 0x4) - (((u32)v10 >= (u32)v9) ^ 1)) * 0xF4240 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)(v10 - v9))) >> 32);
    s32 tickLow = ::svc<0x28, 0x0>(tickHigh);
    s32 timePage = (((*(s32*)0x1FF81000) & 1) << 5) + 0x1FF81000;
    s32 baseTimeLow = field<s32>(timePage, 0x20);
    s32 baseTimeHigh = field<s32>(timePage, 0x24);
    s32 baseTickLow = field<s32>(timePage, 0x28);
    s32 baseTickHigh = field<s32>(timePage, 0x2C);
    s32 tickFrequency = field<s32>(timePage, 0x30);
    s32 v21 = field<s32>(timePage, 0x38);
    s32 v22 = field<s32>(timePage, 0x3C);
    set_cp15<7, 10, 0, 5>(0);
    s32 v23 = tickHigh - baseTickHigh - (((u32)tickLow >= (u32)baseTickLow) ^ 1);
    s32 v24 = (s32)((join(0, 0x3E8) / join(tickFrequency, tickFrequency >> 0x1F)) >> 32);
    s32 v25 = (s32)(join(0, 0x3E8) / join(tickFrequency, tickFrequency >> 0x1F));
    s32 v26 = (s32)(((s64)((u64)(u32)(tickLow - baseTickLow) * (u32)v25)) >> 32);
    s32 v27 = (s32)((s64)((u64)(u32)v24 * (u32)(tickLow - baseTickLow)));
    field<s32>(b40, 0x0) = 0;
    field<s32>(b40, 0x4) = 0;
    s32 v28 = (s32)((s64)((u64)(u32)v23 * (u32)v25));
    s32 v29 = (s32)b40;
    s32 v30 = v28 + v27 + v26;
    s32 v31 = v23 * 0 + ((v23 >> 0x1F) * v25 + (s32)(((s64)((u64)(u32)v23 * (u32)v25)) >> 32)) + (v24 * 0 + ((v24 >> 0x1F) * (tickLow - baseTickLow) + (s32)(((s64)((u64)(u32)v24 * (u32)(tickLow - baseTickLow))) >> 32))) + ((u32)(v28 + v27) < (u32)v27) + (s32)((s64)v23 * v24) + ((u32)(v28 + v27) < (u32)0) + ((u32)(v28 + v27 + v26) < (u32)v26) + baseTimeHigh + ((u32)(v30 + baseTimeLow) < (u32)baseTimeLow);
    s32 v32 = v30 + baseTimeLow - baseTimeLow;
    s32 v33 = -(v31 - baseTimeHigh - (((u32)(v30 + baseTimeLow) >= (u32)baseTimeLow) ^ 1)) - ((0x36EE80 >= (u32)v32) ^ 1);
    field<s32>(b48, 0x0) = 0x36EE80 - v32;
    field<s32>(b48, 0x4) = v33;
    if (-v33 - ((0 >= (u32)(0x36EE80 - v32)) ^ 1) < 0) v29 = (s32)b48;
    s32 v34 = field<s32>(v29, 0x0);
    s32 v35 = (s32)((join(0, v34) / join(0x36EE80, 0)) >> 32);
    s32 v36 = (s32)(join(0, v34) / join(0x36EE80, 0));
    s32 v37 = (s32)(((s64)((u64)(u32)v21 * (u32)v36)) >> 32);
    s32 v38 = (s32)((s64)((u64)(u32)v35 * (u32)v21));
    s32 v39 = (s32)((s64)((u64)(u32)v22 * (u32)v36));
    s32 v40 = v39 + v38 + v37;
    s32 v41 = v40 + (v30 + baseTimeLow);
    s32 v42 = v22 * 0 + ((v22 >> 0x1F) * v36 + (s32)(((s64)((u64)(u32)v22 * (u32)v36)) >> 32)) + (v35 * 0 + ((v35 >> 0x1F) * v21 + (s32)(((s64)((u64)(u32)v35 * (u32)v21)) >> 32))) + ((u32)(v39 + v38) < (u32)v38) + (s32)((s64)v22 * v35) + ((u32)(v39 + v38) < (u32)0) + ((u32)(v39 + v38 + v37) < (u32)v37) + v31 + ((u32)(v40 + (v30 + baseTimeLow)) < (u32)(v30 + baseTimeLow)) - v6 - (((u32)v41 >= (u32)v5) ^ 1);
    s32 v43 = (s32)(join(v11, v12) / join(0xF4240, 0));
    s32 v44 = (s32)((join(v11, v12) / join(0xF4240, 0)) >> 32);
    s32 v45 = (s32)(join(v41 - v5, v42) % join(v43, v44));
    return join(v45 + v5, (s32)((join(v41 - v5, v42) % join(v43, v44)) >> 32) + v6 + ((u32)(v45 + v5) < (u32)v5));
}

s32 nn::gxlow::initialize()
{
    nn::gxlow::lock();
    if (sIsGxlowInitialized) return nn::gxlow::unlock();
    sIsGxlowInitialized = true;
    if (!sIsGxlowSrvInitialized) {
        nn::srv::initialize();
        sIsGxlowSrvInitialized = true;
    }
    const char* sGxlowServiceName2 = sGxlowServiceName;
    nn::srv::GetServiceHandle((nn::Handle*)&sGxlowHandle, sGxlowServiceName2, strlen(sGxlowServiceName2), 0);
    sGspSession = sGxlowHandle;
    nn::gxlow::ipcAcquireRight(&sGspSession, data_003A277C, data_003E2696);
    nn::gxlow::initializeInterruptReceiver((void*)&sInterruptReceiver);
    return nn::gxlow::unlock();
}

void nn::gxlow::waitInterrupt()
{
    nn::gxlow::waitAnyInterrupt();
}

void nn::gxlow::waitAnyInterrupt()
{
    sInterruptReceiver.waitInterrupt();
}

void nn::gxlow::writeHwRegsWithMask(u32 address, void* data, void* mask, u32 size)
{
    nn::gxlow::ipcWriteHwRegsWithMask(nn::gxlow::getSession(), address, data, mask, size);
}

// Whether the service answered that this program is the first to register for its interrupts, so the hardware has to be set up.
bool nn::gxlow::isFirstInitialized()
{
    return data_0041D225;
}

// Returns the callback that was there before.
void* nn::gxlow::setInterruptCallback(void* callback, u32 interrupt)
{
    s32 storeResult;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 previousCallback = 0;
    if (interrupt < 7) {
        s32 isAcquired = 1;
        if (tls() != sInterruptReceiver.mLock.mOwner) {
            do {
                s32 lockState = ldrex((s32)&sInterruptReceiver);
                if (lockState <= 0) {
                    clrex();
                    isAcquired = 0;
                    break;
                }
                storeResult = strex(-lockState, (s32)&sInterruptReceiver);
            } while (storeResult != 0);
            if (isAcquired != 0) {
                sInterruptReceiver.mLock.mOwner = tls();
            } else {
                sInterruptReceiver.mLock.enterImplWithoutBarrier();
            }
        }
        data_0041D1B8 = (S_0041D1B8*)((u8*)data_0041D1B8 + 0x1);
        s32 v7 = (interrupt << 2) + (s32)&sInterruptReceiver;
        s32 replacedCallback = field<s32>(v7, 0x10);
        field<s32>(v7, 0x10) = (s32)callback;
        s32 lockCount = (s32)((u8*)data_0041D1B8 + -0x1);
        data_0041D1B8 = (S_0041D1B8*)lockCount;
        if (lockCount == 0) {
            sInterruptReceiver.mLock.mOwner = 0;
            do {
                v10 = ldrex((s32)&sInterruptReceiver);
                v11 = strex(-v10, (s32)&sInterruptReceiver);
            } while (v11 != 0);
            if (-v10 > 1) v12 = ::svc<0x22, 0x3f>(v13, sAddressArbiter, (s32)&sInterruptReceiver, 0, 1, (s32)&sInterruptReceiver, interrupt);
        }
        previousCallback = replacedCallback;
    }
    return (void*)previousCallback;
}

s32 func_00107C0C()
{
    return data_003E26A0;
}

s32 nn::gxlow::ipcReleaseRight(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x170000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::gxlow::ipcRestoreVramSystemArea(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x1A0000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void nn::applet::stopNotificationThread()
{
    s32 signaledIndex;
    nn::Handle handle;
    s32 v2;
    s32 v12;
    sIsAptThreadExiting = true;
    s32 result = ::svc<0x18, 0x1>(v2, sAptNotificationEvent);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
    handle.mValue = sAptNotificationThread.mHandle;
    s32 waitResult = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, -1);
    if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
    sAptNotificationThread.mCanFinalize = true;
    sAptNotificationThread.join();
    s32 handle2 = sAptNotificationThread.mHandle;
    if (handle2 != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, handle2);
        sAptNotificationThread.mHandle = 0;
    }
}

void nn::applet::replySleepNotificationComplete()
{
    s32 v10;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcReplySleepNotificationComplete(sAppletId);
    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    s32 releaseResult = ::svc<0x14, 0x1>(v10, sAptMutex);
    if ((s32)((u32)releaseResult >> 0x1F) == 0) return;
    nn::err::handleFailedResult(releaseResult);
}

s32 nn::applet::ipcAppletUtility(s32 command, void* input, u32 inputSize, void* output, u32 outputSize, s32* result)
{
    s32 v4;
    field<s32>(tls(), 0x80) = 0x4B00C2;
    field<s32>(tls(), 0x84) = command;
    field<s32>(tls(), 0x88) = inputSize;
    field<s32>(tls(), 0x8C) = outputSize;
    field<s32>(tls(), 0x90) = 0x400 | inputSize << 0xE | 2;
    field<s32>(tls(), 0x94) = (s32)input;
    s32 savedDescriptor = field<s32>(tls(), 0x180);
    s32 savedAddress = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | outputSize << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)output;
    s32 svcResult = ::svc<0x32, 0x1>(v4, sAptSession);
    field<s32>(tls(), 0x180) = savedDescriptor;
    field<s32>(tls(), 0x184) = savedAddress;
    if ((svcResult & (s32)0x80000000) >= 0) {
        *result = field<s32>(tls(), 0x88);
        svcResult = field<s32>(tls(), 0x84);
    }
    return svcResult;
}

s32 nn::applet::ipcSendParameter(s32 senderId, s32 receiverId, s32 command, void* parameter, u32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x84) = senderId;
    field<s32>(tls(), 0x88) = receiverId;
    field<s32>(tls(), 0x8C) = command;
    field<s32>(tls(), 0x90) = parameterSize;
    field<s32>(tls(), 0x94) = 0;
    field<s32>(tls(), 0x9C) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0xA0) = (s32)parameter;
    field<s32>(tls(), 0x98) = handle;
    field<s32>(tls(), 0x80) = 0xC0104;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcCancelParameter(bool checksSender, s32 senderId, bool checksReceiver, s32 receiverId, bool* isCanceled)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xF0100;
    field<u8>(tls(), 0x84) = checksSender;
    field<s32>(tls(), 0x88) = senderId;
    field<u8>(tls(), 0x8C) = checksReceiver;
    field<s32>(tls(), 0x90) = receiverId;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)isCanceled = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::ipcGlanceParameter(s32* senderId, s32 appletId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle)
{
    s32 v4;
    field<s32>(tls(), 0x88) = parameterSize;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0xE0080;
    s32 savedDescriptor = field<s32>(tls(), 0x180);
    s32 savedAddress = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)parameter;
    s32 result = ::svc<0x32, 0x1>(v4, sAptSession);
    field<s32>(tls(), 0x180) = savedDescriptor;
    field<s32>(tls(), 0x184) = savedAddress;
    if ((result & (s32)0x80000000) >= 0) {
        *senderId = field<s32>(tls(), 0x88);
        *command = field<s32>(tls(), 0x8C);
        *readSize = field<s32>(tls(), 0x90);
        *handle = field<s32>(tls(), 0x98);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::ipcReplySleepQuery(s32 appletId, s32 reply)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = (s32)data_003E0080;
    field<u8>(tls(), 0x88) = reply;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcReceiveParameter(s32* senderId, s32 appletId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle)
{
    s32 v4;
    field<s32>(tls(), 0x88) = parameterSize;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0xD0080;
    s32 savedDescriptor = field<s32>(tls(), 0x180);
    s32 savedAddress = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)parameter;
    s32 result = ::svc<0x32, 0x1>(v4, sAptSession);
    field<s32>(tls(), 0x180) = savedDescriptor;
    field<s32>(tls(), 0x184) = savedAddress;
    if ((result & (s32)0x80000000) >= 0) {
        *senderId = field<s32>(tls(), 0x88);
        *command = field<s32>(tls(), 0x8C);
        *readSize = field<s32>(tls(), 0x90);
        *handle = field<s32>(tls(), 0x98);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cam::ipcGetSleepCamera(u8* cameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)data_003C0000;
    s32 result = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((result & (s32)0x80000000) >= 0) {
        *cameras = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cam::ipcGetActivatedCamera(u8* cameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)data_003B0000;
    s32 result = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((result & (s32)0x80000000) >= 0) {
        *cameras = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

nn::fnd::Date::Date(s32* year, s32* month, s32* day)
{
    mYear = *year;
    mMonth = *month;
    mDay = *day;
    mIsValid = nn::fnd::isValidDate(year, month, day);
}

nn::fnd::TimeOfDay::TimeOfDay(s32* hour, s32* minute, s32* second)
{
    mHour = *hour;
    mMinute = *minute;
    mSecond = *second;
}
