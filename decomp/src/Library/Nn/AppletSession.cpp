#include "Library/Nn/AppletSession.hpp"

#include "Library/Cfl/CflManager.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectMiiNewFile.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Os/ThreadArgument.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern const char data_003A200C[];
extern s32 data_003A20BC;
extern s32 sNdmInitializeCount;
extern const char* sDefaultAptServiceName;
extern const char* sAptServiceName;
extern void* sResultPanicHandler;

bool nn::applet::isActive()
{
    return sIsAppletActive;
}

s32 nn::applet::waitForStarting(s32* senderId, void* parameter, u32 parameterSize, u32* readSize, s32* handle, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 receivedHandle;
    u32 receivedSize;
    s32 receivedCommand;
    s32 receivedSenderId;
    s32 lockFlags;
    s32 appletType;
    s32 result;
    s32 wakeupState = 0;
    s32 lastSenderId = wakeupState;
    s32 transitionState = nn::applet::getTransitionState();
    nn::applet::setTransitionState(0);
    if (transitionState == 0x63) {
        if (senderId) *senderId = wakeupState;
        if (readSize) *readSize = wakeupState;
        if (handle) *handle = sNoHandle;
        return 0;
    }
    nn::applet::notifyToWait();
    nn::applet::setInactive();
    for (;;) {
        receivedHandle = 0;
        s32 isFinished = 1;
        s32 isAccepted = isFinished;
        result = nn::applet::waitForParameter(&receivedSenderId, &receivedCommand, parameter, parameterSize, &receivedSize, &receivedHandle, timeoutLow, timeoutHigh);
        if ((s32)(s32)0xFBC00000 != result << 0x16) {
            if ((result >> 0x1F) + 1 != 0) {
                void* receiveCallback = sReceiveCallback;
                if (receiveCallback) isAccepted = ((s32 (*)(s32, s32, s32, s32, s32, s32, s32, s32))receiveCallback)((s32)sReceiveCallbackArg, receivedSenderId, receivedCommand, (s32)parameter, parameterSize, receivedSize, receivedHandle, timeoutHigh);
            }
            wakeupState = receivedCommand;
            lastSenderId = receivedSenderId;
            if (readSize) *readSize = receivedSize;
            isFinished = isAccepted;
            if (handle) *handle = receivedHandle;
        }
        if ((s8)isFinished != 0) {
            if (senderId) *senderId = lastSenderId;
            if ((result >> 0x1F) + 1 == 0) break;
            if (wakeupState == 1 || wakeupState == 0xB || wakeupState == 0xA || wakeupState == 0xC || wakeupState == 0xD || wakeupState == 0xF || wakeupState == 0xE || wakeupState == 0x11) {
                nn::applet::setActive();
                break;
            }
        }
    }
    if ((s32)(s32)0xFBC00000 == result << 0x16) return -1;
    if (nn::applet::getAppletType() == 0 && transitionState != 3 && wakeupState != 0xC && wakeupState != 1) {
        nn::applet::assignGraphicsRight(true);
        s32 restoreResult = nn::applet::restoreVramSystemArea();
        if ((s32)((u32)restoreResult >> 0x1F) != 0) nn::applet::handleFailedResult(restoreResult);
    }
    s32 command = wakeupState;
    if (command == 0xD) {
        wakeupState = 5;
        nn::dsp::orderToWaitForFinalize();
    } else {
        if (command > 0xD) {
            if (wakeupState == 0xE) {
                wakeupState = 6;
                goto L96;
            }
            if (wakeupState == 0xF) {
                wakeupState = 7;
                sPendingHomeButtonState = 1;
                sIsWakeupToJumpHome = true;
                goto L96;
            }
            if (wakeupState == 0x11) {
                wakeupState = 9;
                goto LA8;
            }
        } else {
            if (wakeupState == 1) goto L96;
            if (wakeupState == 0xA) {
                wakeupState = 2;
                goto L96;
            }
            if (wakeupState == 0xB) {
                wakeupState = 3;
                goto L96;
            }
            if (wakeupState == 0xC) {
                wakeupState = 4;
                nn::dsp::orderToWaitForFinalize();
                nn::applet::setOrderedToClose();
                goto LA8;
            }
        }
        wakeupState = 1;
    L96:;
        nn::applet::setDspActive(true);
        if (transitionState == 0xE || transitionState == 5) nn::cam::setApplicationActive(true);
        if (wakeupState != 1 && wakeupState != 2 && wakeupState != 3 && wakeupState != 4 && wakeupState != 5 && wakeupState != 6 && wakeupState != 9) goto LBA;
    }
LA8:;
    lockFlags = 0;
    appletType = nn::applet::getAppletType();
    if (appletType == 0) {
        lockFlags = 16;
    } else if (appletType == 1) {
        lockFlags = 32;
    } else if (appletType == 2) {
        lockFlags = 64;
    } else if (appletType == 3) {
        lockFlags = 128;
    }
    nn::applet::unlockTransition(lockFlags);
    nn::applet::sleepIfShellClosed();
LBA:;
    if (wakeupState == 7) nn::applet::lockTransition(1, true);
    if (transitionState == 0xE || transitionState == 4 || transitionState == 5 || transitionState == 0x12) {
        if (wakeupState != 4 && wakeupState != 5) nn::applet::assignGraphicsRight(true);
        if (nn::applet::getAppletType() == 0 && wakeupState != 7) {
            sPendingHomeButtonState = 0;
            nn::applet::unlockTransition(1);
            nn::applet::sleepIfShellClosed();
        }
    }
    return wakeupState;
}

s32 nn::svc::CreateEvent(nn::Handle* event, s32 resetType)
{
    s32 newHandle;
    s32 result = ::svc<0x17, 0x2>(newHandle, resetType);
    event->mValue = newHandle;
    return result;
}

// The error screen gets the address that this returns to.
void nn::applet::handleFailedResult(s32 result)
{
    enum { cLevel_Info = 1, cLevel_Status = -7 };
    s32 level = result >> 27;
    if (level == cLevel_Info || level == cLevel_Status) return;
    nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
}

s32 nn::applet::lockAndOpenSession()
{
    s32 index;
    nn::Handle handle;
    handle.mValue = sAptMutex;
    s32 result = nn::svc::WaitSynchronizationN(&index, &handle, 1, false, -1, -1);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
    return nn::applet::openSession();
}

s32 nn::applet::closeSession()
{
    s32 closeResult;
    s32 v2;
    s32 session = sAptSession;
    if (session == 0) {
        closeResult = (s32)(s32)0xE0A0CFF8;
    } else {
        closeResult = ::svc<0x23, 0x1>(v2, session);
        sAptSession = data_003A20BC;
    }
    s32 result = closeResult;
    if ((s32)((u32)closeResult >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    return result;
}

s32 nn::applet::openSession()
{
    s32 openResult;
    const char* defaultServiceName = sDefaultAptServiceName;
    if (!sAptServiceName) sAptServiceName = defaultServiceName;
    if (sAptSession != 0) {
        openResult = (s32)(s32)0xE0A0CFF9;
    } else {
        const char* serviceName = sAptServiceName;
        if (!serviceName) serviceName = "NONE";
        openResult = nn::srv::GetServiceHandle((nn::Handle*)&sAptSession, serviceName, strlen(serviceName), 0);
    }
    s32 result = openResult;
    if ((s32)((u32)openResult >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    return result;
}

void nn::applet::releaseGraphicsRight()
{
    if (!sHasGraphicsRight) return;
    sHasGraphicsRight = false;
    s32 result = nn::gxlow::releaseRight();
    if ((s32)(s32)0x81400000 == result << 0x16 || (s32)(s32)0xFDC00000 == result << 0x16 || (s32)((u32)result >> 0x1F) == 0) return;
    nn::applet::handleFailedResult(result);
}

// The error screen gets the address that this returns to.
void nn::err::throwFatalResult(s32 result)
{
    nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
}

s32 nn::applet::callWithSession(void* function, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 startTickHigh;
    s32 tickHigh;
    s32 result;
    s32 v9;
    s32 startTickLow = ::svc<0x28, 0x0>(startTickHigh);
    for (;;) {
        result = ((s32 (*)(s32))function)(nn::applet::lockAndOpenSession());
        nn::applet::closeSession();
        s32 releaseResult = ::svc<0x14, 0x1>(v9, sAptMutex);
        if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
        if ((result >> 0x1F) + 1 != 0) break;
        s32 sNoWaitLow2 = sNoWaitLow;
        if (timeoutHigh == sNoWaitHigh && timeoutLow == sNoWaitLow2) break;
        s32 sInfiniteTimeoutLow2 = sInfiniteTimeoutLow;
        if (timeoutHigh != sInfiniteTimeoutHigh || timeoutLow != sInfiniteTimeoutLow2) {
            s32 tickLow = ::svc<0x28, 0x0>(tickHigh);
            s32 elapsedHigh = tickHigh - startTickHigh - (((u32)tickLow >= (u32)startTickLow) ^ 1);
            s32 v15 = (s32)((s64)((u64)(u32)3 * (u32)(tickLow - startTickLow)));
            s32 v16 = (s32)((s64)((u64)(u32)elapsedHigh * (u32)(s32)(s32)0xBAD34AEE));
            s32 v17 = (s32)(((s64)((u64)(u32)(tickLow - startTickLow) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v18 = elapsedHigh * 0 + ((elapsedHigh >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)elapsedHigh * (u32)(s32)(s32)0xBAD34AEE)) >> 32)) + ((s16)3 * (s16)0 + ((tickLow - startTickLow) * 0 + (s32)(((s64)((u64)(u32)3 * (u32)(tickLow - startTickLow))) >> 32))) + ((u32)(v16 + v15) < (u32)v15) + (s32)((s64)elapsedHigh * 3) + ((u32)(v16 + v15) < (u32)0) + ((u32)(v17 + (v16 + v15)) < (u32)(v16 + v15));
            s32 v19 = v17 + (v16 + v15);
            if (timeoutHigh - v18 - (((u32)timeoutLow >= (u32)v19) ^ 1) < 0) break;
        }
        if ((result & 0x3FF) != 0x3F0 && (result & 0x3FF) != 8 && (result & 0x3FF) != 2) break;
        nn::os::sleep(sRetryIntervalLow, sRetryIntervalHigh);
    }
    return result;
}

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

// A failure that nobody handles. The error screen gets the address that this returns to.
void nn::err::handleFailedResult(s32 result)
{
    enum { cLevel_Info = 1, cLevel_Status = -7, cLevel_Fatal = -1 };
    s32 level = result >> 27;
    if (((*(const u8*)0x1FF80014 | data_003E23A4) & 1) == 0) {                  // neither a console that was sold nor taken for one
        if (level == cLevel_Fatal) nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
        nn::dbg::callResultPanicHandler(result, "", 0, "");
    } else if (level != cLevel_Status && level != cLevel_Info) {
        nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
    }
}

s32 nn::os::startThread(nn::os::Thread* thread, nn::os::ThreadArgumentInfo* argumentInfo, void* function, void* argument, u32 stackTop, s32 priority, s32 coreNo, bool isAutoStack)
{
    nn::Handle handle;
    s32 threadPriority;
    s32 argumentCopy = stackTop - argumentInfo->mSize & ~7;
    ((void (*)(s32, s32))argumentInfo->mCopy)((s32)argument, argumentCopy);
    s32 startInfo = argumentCopy - 0x18 & ~7;
    field<s32>(startInfo, 0x0) = (s32)argumentInfo->mDestroy;
    field<s32>(startInfo, 0x4) = (s32)argumentInfo->mInvoke;
    field<s32>(startInfo, 0x8) = (s32)function;
    field<s32>(startInfo, 0xC) = argumentCopy;
    field<u8>(startInfo, 0x14) = isAutoStack;
    field<s32>(startInfo, 0x10) = stackTop;
    if ((u32)priority <= 32) {
        threadPriority = priority + 32;
    } else if ((u32)(priority + (s32)(s32)0xAEF62B00) <= 0x27) {
        threadPriority = priority + (s32)(s32)0xAEF62B18;
    } else {
        threadPriority = priority + (s32)(s32)0x93725B00;
        if ((u32)threadPriority > 64) threadPriority = -1;
    }
    s32 result = nn::svc::CreateThread(&handle, (s32)&nn::os::runThread, startInfo, startInfo, threadPriority, coreNo);
    if ((s32)((u32)result >> 0x1F) == 0) {
        thread->mHandle = handle.mValue;
        thread->mCanFinalize = false;
        result = 0;
        field<u8>(thread, 0x5) = 0;
    }
    return result;
}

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

s32 nn::applet::getAppletType()
{
    return sAppletAttributes & 7;
}

bool nn::applet::isInitialized()
{
    return sIsAppletInitialized;
}

s32 nn::srv::GetServiceHandle(nn::Handle* session, const char* name, s32 nameLength, u32 flags)
{
    if (sSrvInitializeCount <= 0) return (s32)(s32)0xD8A067F8;
    if (nameLength <= 8) return nn::srv::ipcGetServiceHandle(&session->mValue, name, nameLength, flags);
    return (s32)(s32)0xD9006405;
}

u32 strlen(const char* string)
{
    s32 zeroBytes;
    const char* p = &string[1];
    while (((s32)string & 3) != 0) {
        char letter = *string;
        string = &string[1];
        if (letter == 0) return (s32)&string[(s32)p * -1];
    }
    do {
        s32 word = field<s32>(string, 0x0);
        string = &string[4];
        zeroBytes = word + (s32)(s32)0xFEFEFEFF & ~word & (s32)0x80808080;
    } while (zeroBytes == 0);
    const char* length = &string[(s32)p * -1];
    if (zeroBytes << 0x18 != 0) return (s32)&length[-3];
    if (zeroBytes << 16 != 0) return (s32)&length[-2];
    if (zeroBytes << 8 != 0) length = &length[-1];
    return (s32)length;
}

s32 nn::dbg::callResultPanicHandler(s32 result, const char* file, s32 line, const char* format)
{
    s32 args[] = { 0 };
    ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))sResultPanicHandler)(result, (s32)file, line, (s32)format, (s32)args, 0, result, (s32)file, line, (s32)format);
    return 0;
}

void initializeExceptionGlobals()
{
    field<s32>(tls(), 0x5C) = tls() + 0x60;
    field<s32>(tls(), 0x60) = 0;
    field<s32>(tls(), 0x64) = (s32)&terminateProgram;
    field<s32>(tls(), 0x68) = (s32)&abortWith;
    field<u8>(tls(), 0x6C) = 0;
    field<s32>(tls(), 0x70) = 0;
    field<s32>(tls(), 0x74) = 0;
    field<s32>(tls(), 0x78) = 0;
    u8* exceptionBuffer = NULL;
    if (exceptionBuffer) exceptionBuffer = allocateExceptionBuffer();
    field<s32>(tls(), 0x7C) = (s32)exceptionBuffer;
}

void nn::os::clearTlsSlots()
{
    s32 slot = tls() - 4;
    s32 i = 8;
    do {
        field<s32>(slot, 0x4) = 0;
        i--;
        field<s32>(slot, 0x8) = 0;
        slot += 8;
    } while (i != 0);
}

void nn::os::AddressSpaceManager::initialize(u32 start, u32 size)
{
    s32 isStoreFailed;
    if (this) {
        mBlocks = NULL;
        mLock.mLock = 0;
        mLock.mOwner = 0;
        mLock.mLockCount = -1;
        mEnd = 0;
        mStart = 0;
    }
    if ((s32)mStart == 0 && (s32)mEnd == 0) {
        do {
            s32 lockValue = ldrex((s32)&mLock);
            isStoreFailed = strex(1, (s32)&mLock);
        } while (isStoreFailed != 0);
        mLock.mOwner = 0;
        mLock.mLockCount = 0;
        mStart = start;
        mEnd = start + size;
    }
}
