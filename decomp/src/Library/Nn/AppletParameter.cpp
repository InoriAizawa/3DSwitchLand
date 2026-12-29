#include "Library/Nn/AppletParameter.hpp"

#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FatalErrorInfo.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern s32 cCurrentProcessHandle;
extern const char* cErrorPortName;

nn::gr::RenderState::RenderState()
{
    mBlend.mIsEnabled = false;
    mBlend.mEquationRgb = 0;
    mBlend.mEquationAlpha = 0;
    mBlend.mSrcFactorRgb = 6;
    mBlend.mSrcFactorAlpha = 6;
    mBlend.mDstFactorRgb = 7;
    mBlend.mDstFactorAlpha = 7;
    mBlend.mConstantRed = 0xFF;
    mBlend.mConstantGreen = 0xFF;
    mBlend.mConstantBlue = 0xFF;
    mBlend.mConstantAlpha = 0xFF;
    mBlend.mRenderState = this;
    mLogicOp.mIsEnabled = false;
    mLogicOp.mOperation = 6;
    mLogicOp.mRenderState = this;
    mShadowMap.mIsEnabled = false;
    mShadowMap.mIsPerspective = true;
    mShadowMap.mDepthBias = 0.0f;
    mShadowMap.mDepthScale = 1.0f;
    mShadowMap.mPenumbraScale = 0.0f;
    mShadowMap.mPenumbraBias = 1.0f;
    mShadowMap.mRenderState = this;
    mAlphaTest.mIsEnabled = false;
    mAlphaTest.mReference = 0;
    mAlphaTest.mFunction = 0;
    mAlphaTest.mRenderState = this;
    mStencilTest.mIsEnabled = false;
    mStencilTest.mWriteMask = 0xFF;
    mStencilTest.mFunction = 1;
    mStencilTest.mReference = 0;
    mStencilTest.mMask = 0xFF;
    mStencilTest.mFailOperation = 0;
    mStencilTest.mDepthFailOperation = 0;
    mStencilTest.mDepthPassOperation = 0;
    mStencilTest.mRenderState = this;
    mColorMask = 0xF;
    mDepthTest.mIsEnabled = true;
    mDepthTest.mIsWriteEnabled = true;
    mDepthTest.mFunction = 4;
    mDepthTest.mRenderState = this;
    mCullFace.mIsEnabled = true;
    mCullFace.mFrontFace = 1;
    mCullFace.mCulledFace = 1;
    mCullFace.mRenderState = this;
    mWBuffer.mWScale = 0.0f;
    mWBuffer.mIsPolygonOffsetEnabled = false;
    mWBuffer.mPolygonOffsetUnits = 0.0f;
    mWBuffer.mDepthRangeNear = 0.0f;
    mWBuffer.mDepthRangeFar = 1.0f;
    mWBuffer.mDepthBits = 0x18;
    mWBuffer.mRenderState = this;
    mFrameBufferAccess.mRenderState = this;
}

s32 nn::applet::receiveParameter(s32* senderId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle, s32 isNoWait)
{
    s32 receivedHandle;
    s32 dummyReadSize[1];
    s32 dummyParameter[1];
    s32 dummyCommand[1];
    s32 dummySenderId[1];
    s32 result;
    s32 v12;
    s32 v15;
    s32 v16;
    s32* senderOut = senderId;
    s32* commandOut = command;
    void* parameterOut = parameter;
    u32* readSizeOut = readSize;
    s32* handleOut = handle;
    u32 size = parameterSize;
    if (isNoWait == 0) {
        sAptParameterReceivedEvent.wait();
    } else if (!sAptParameterReceivedEvent.tryWait()) {
        return (s32)(s32)0xC8A0CFEF;
    }
    s32 pendingCommand = sPendingAptCommand;
    if (pendingCommand == 0) {
        if (!senderOut) senderOut = (s32*)dummySenderId;
        if (!commandOut) commandOut = (s32*)dummyCommand;
        if (!parameterOut) size = 0;
        if ((s32)size == 0) parameterOut = dummyParameter;
        if (!readSizeOut) readSizeOut = (u32*)dummyReadSize;
        if (!handleOut) handleOut = &receivedHandle;
        receivedHandle = 0;
        nn::applet::lockAndOpenSession();
        result = nn::applet::ipcReceiveParameter(senderOut, sAppletId, commandOut, parameterOut, size, readSizeOut, handleOut);
        nn::applet::closeSession();
        s32 releaseResult = ::svc<0x14, 0x1>(v12, sAptMutex);
        if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
        s32 unusedHandle = receivedHandle;
        if (unusedHandle != 0) v15 = ::svc<0x23, 0x1>(v16, unusedHandle);
    } else {
        *commandOut = pendingCommand;
        sPendingAptCommand = 0;
        sAptParameterReceivedEvent.clearSignal();
        if (senderOut) *senderOut = 0;
        if (readSizeOut) *readSizeOut = 0;
        result = 0;
        if (handleOut) *handleOut = sNoHandle;
    }
    sAptParameterReceivedEvent.clearSignal();
    return result;
}

// Remembers which cameras are on and turns them off, for the time the application is not in front.
void nn::cam::suspend()
{
    s32 cameras[2];
    if (sIsCameraInitialized && (nn::cam::ipcGetActivatedCamera((u8*)((s32)cameras + 4)) & (s32)0x80000000) >= 0 && (nn::cam::ipcGetSleepCamera((u8*)cameras) & (s32)0x80000000) >= 0) {
        sSuspendedCameras = field<u8>(cameras, 0x4) | field<u8>(cameras, 0x0);
        if ((nn::cam::ipcSetSleepCamera(0) & (s32)0x80000000) >= 0) nn::cam::ipcActivate(0);
    }
}

void nn::applet::unlockTransition(s32 transition)
{
    s32 input[1];
    field<s32>(input, 0x0) = transition;
    nn::applet::callAppletUtility(7, input, 4, NULL, 0, NULL);
}

void nn::dsp::orderToWaitForFinalize()
{
    if (sIsDspSleeping) {
        for (s32 i = 0; i < 8; i++) {
            s32 sDspOrderToWaitForFinalizeCallbacks2 = sDspOrderToWaitForFinalizeCallbacks[i];
            if (sDspOrderToWaitForFinalizeCallbacks2 != 0) ((void (*)())sDspOrderToWaitForFinalizeCallbacks2)();
        }
        sIsDspSleeping = false;
    }
}

void nn::applet::assignGraphicsRight(bool isAcquired)
{
    s32 result;
    if (!isAcquired) {
        if (sHasGraphicsRight) {
            sHasGraphicsRight = false;
            result = nn::gxlow::releaseRight();
            if ((s32)(s32)0x81400000 != result << 0x16 && (s32)(s32)0xFDC00000 != result << 0x16 && (s32)((u32)result >> 0x1F) != 0) goto L16;
        }
    } else {
        sHasGraphicsRight = true;
        result = nn::gxlow::acquireRight();
        if ((s32)((u32)result >> 0x1F) != 0) goto L16;
    }
    return;
L16:;
    nn::applet::handleFailedResult(result);
}

s32 nn::applet::waitForParameter(s32* senderId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle, s32 timeoutLow, s32 timeoutHigh)
{
    s32 startTickHigh;
    s32 result;
    s32 nowHigh;
    s32 sInfiniteTimeoutLow2 = sInfiniteTimeoutLow;
    if (timeoutHigh == sInfiniteTimeoutHigh && timeoutLow == sInfiniteTimeoutLow2) return nn::applet::receiveParameter(senderId, command, parameter, parameterSize, readSize, handle, 0);
    s32 startTick = ::svc<0x28, 0x0>(startTickHigh);
    for (;;) {
        result = nn::applet::receiveParameter(senderId, command, parameter, parameterSize, readSize, handle, 1);
        if ((result >> 0x1F) + 1 != 0) break;
        if ((s32)(s32)0xFBC00000 == result << 0x16) {
            s32 sNoWaitLow2 = sNoWaitLow;
            if (timeoutHigh == sNoWaitHigh && timeoutLow == sNoWaitLow2) break;
            s32 nowLow = ::svc<0x28, 0x0>(nowHigh);
            s32 tickDifferenceHigh = nowHigh - startTickHigh - (((u32)nowLow >= (u32)startTick) ^ 1);
            s32 v9 = (s32)(((s64)((u64)(u32)(nowLow - startTick) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v10 = (s32)((s64)((u64)(u32)3 * (u32)(nowLow - startTick)));
            s32 v11 = (s32)((s64)((u64)(u32)tickDifferenceHigh * (u32)(s32)(s32)0xBAD34AEE));
            s32 elapsedHigh = tickDifferenceHigh * 0 + ((tickDifferenceHigh >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)tickDifferenceHigh * (u32)(s32)(s32)0xBAD34AEE)) >> 32)) + ((s16)3 * (s16)0 + ((nowLow - startTick) * 0 + (s32)(((s64)((u64)(u32)3 * (u32)(nowLow - startTick))) >> 32))) + ((u32)(v11 + v10) < (u32)v10) + (s32)((s64)tickDifferenceHigh * 3) + ((u32)(v11 + v10) < (u32)0) + ((u32)(v11 + v10 + v9) < (u32)v9);
            s32 elapsedLow = v11 + v10 + v9;
            if (timeoutHigh - elapsedHigh - (((u32)timeoutLow >= (u32)elapsedLow) ^ 1) < 0) break;
        }
        nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
    return result;
}

s32 nn::applet::callAppletUtility(s32 utility, void* input, u32 inputSize, void* output, u32 outputSize, s32* result)
{
    s32 utilityResult;
    s32 dummyOutput;
    s32 dummyInput;
    s32 v11;
    dummyInput = 0;
    dummyOutput = 0;
    nn::applet::lockAndOpenSession();
    void* outputArea = output;
    s32 outputAreaSize = 0;
    if ((u32)(s32)outputArea != (u32)outputAreaSize) {
        outputArea = (void*)outputSize;
        outputAreaSize = 0;
    }
    s32 callResult = nn::applet::ipcAppletUtility(utility, !input || (s32)inputSize == 0 ? (void*)&dummyInput : (void*)input, !input || (s32)inputSize == 0 ? 1 : (s32)inputSize, (u32)(s32)outputArea == (u32)outputAreaSize ? (void*)&dummyOutput : (void*)output, !output || (s32)outputSize == 0 ? 1 : (s32)outputSize, &utilityResult);
    if ((s32)((u32)callResult >> 0x1F) != 0) nn::applet::handleFailedResult(callResult);
    if (!output || (s32)outputSize == 0) utilityResult = 0;
    if (result) *result = utilityResult;
    nn::applet::closeSession();
    s32 releaseResult = ::svc<0x14, 0x1>(v11, sAptMutex);
    if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
    return callResult;
}

s32 nn::applet::sendParameter(s32 receiverId, s32 command, void* parameter, u32 parameterSize, s32 handle, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 startTickHigh;
    s32 v12;
    s32 v14;
    s32 v16;
    s32 v20;
    s32 result;
    s32 nowHigh;
    s32 startTick = ::svc<0x28, 0x0>(startTickHigh);
    for (;;) {
        void* size = (void*)parameterSize;
        void* data = parameter;
        if ((u32)(s32)size > (u32)0x1000) nn::dbg::breakAsPanic();
        if (!data || !size) {
            data = NULL;
            size = data;
        }
        nn::applet::lockAndOpenSession();
        s32 sendResult = nn::applet::ipcSendParameter(sAppletId, receiverId, command, data, (s32)size, handle);
        if ((sendResult >> 0x1F) + 1 != 0 && (s32)((u32)(command & 0x10000) >> 16) != 0) {
            nn::applet::stopNotificationThread();
            s32 threadExitEvent = sAptThreadExitEvent;
            if (threadExitEvent != 0) {
                s32 v11 = ::svc<0x23, 0x1>(v12, threadExitEvent);
                sAptThreadExitEvent = 0;
            }
            s32 notificationEvent = sAptNotificationEvent;
            if (notificationEvent != 0) {
                s32 v13 = ::svc<0x23, 0x1>(v14, notificationEvent);
                sAptNotificationEvent = 0;
            }
            s32 parameterEvent = sAptParameterEvent;
            if (parameterEvent != 0) {
                s32 v15 = ::svc<0x23, 0x1>(v16, parameterEvent);
                sAptParameterEvent = 0;
            }
        }
        nn::applet::closeSession();
        s32 releaseResult = ::svc<0x14, 0x1>(v20, sAptMutex);
        if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
        if ((sendResult >> 0x1F) + 1 == 0) {
            result = sendResult;
            if (0x800000 != sendResult << 0x16) break;
        } else {
            result = sendResult;
            if ((sendResult >> 0x1F) + 1 != 0) break;
        }
        s32 sNoWaitLow2 = sNoWaitLow;
        if (timeoutHigh == sNoWaitHigh && timeoutLow == sNoWaitLow2) break;
        s32 sInfiniteTimeoutLow2 = sInfiniteTimeoutLow;
        if (timeoutHigh != sInfiniteTimeoutHigh || timeoutLow != sInfiniteTimeoutLow2) {
            s32 nowLow = ::svc<0x28, 0x0>(nowHigh);
            s32 tickDifferenceHigh = nowHigh - startTickHigh - (((u32)nowLow >= (u32)startTick) ^ 1);
            s32 v27 = (s32)(((s64)((u64)(u32)(nowLow - startTick) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v28 = (s32)((s64)((u64)(u32)3 * (u32)(nowLow - startTick)));
            s32 v29 = (s32)((s64)((u64)(u32)tickDifferenceHigh * (u32)(s32)(s32)0xBAD34AEE));
            s32 elapsedHigh = tickDifferenceHigh * 0 + ((tickDifferenceHigh >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)tickDifferenceHigh * (u32)(s32)(s32)0xBAD34AEE)) >> 32)) + ((s16)3 * (s16)0 + ((nowLow - startTick) * 0 + (s32)(((s64)((u64)(u32)3 * (u32)(nowLow - startTick))) >> 32))) + ((u32)(v29 + v28) < (u32)v28) + (s32)((s64)tickDifferenceHigh * 3) + ((u32)(v29 + v28) < (u32)0) + ((u32)(v29 + v28 + v27) < (u32)v27);
            s32 elapsedLow = v29 + v28 + v27;
            if (timeoutHigh - elapsedHigh - (((u32)timeoutLow >= (u32)elapsedLow) ^ 1) < 0) break;
        }
        nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
    return result;
}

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

void nn::applet::setDspActive(bool isActive)
{
    s32 isSleeping;
    if (!isActive) {
        if (!nn::dsp::isComponentLoaded()) return;
        nn::dsp::sleepForApplet();
        isSleeping = 1;
    } else {
        if (!sIsDspSleepingForApplet) return;
        nn::dsp::wakeUp();
        isSleeping = 0;
    }
    sIsDspSleepingForApplet = isSleeping;
}

s32 nn::applet::getSleepNotificationState()
{
    return sSleepNotificationState;
}

s32 nn::applet::getHomeButtonState()
{
    return sHomeButtonState;
}

s32 nn::svc::ConnectToPort(nn::Handle* session, const char* portName)
{
    s32 v2;
    s32 result = ::svc<0x2d, 0x2>(v2, (s32)portName);
    session->mValue = v2;
    return result;
}

// Hands the error to the system's error screen and, unless the type is 2, never comes back.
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
    if (value > 1) nn::os::arbitrateAddress(sAddressArbiter, &section.mLock, cArbitrationType_Signal, 1);
}

static s32 connectErrorPort()
{
    if (sErrorPortSession == 0) {
        s32 result = nn::svc::ConnectToPort((nn::Handle*)&sErrorPortSession, cErrorPortName);
        if (result < 0) return result;
    }
    return 0;
}

static void waitForever()
{
    nn::os::LightEvent event;
    event.mState = 0;
    do {
        ldrex((s32)&event.mState);
    } while (strex(-2, (s32)&event.mState) != 0);
    event.wait();
}

// Hands the failure to the system's error screen and doesn't come back unless it was only to be written down.
void nn::err::reportFatalError(nn::err::FatalErrorInfo* info)
{
    enum { cType_OnlyLog = 2 };

    enterSection(sFatalErrorLock);
    if (connectErrorPort() >= 0) {
        nn::svc::GetProcessId(&info->mProcessId, *(const nn::Handle*)&cCurrentProcessHandle);
        s32 session = sErrorPortSession;
        nn::ipcSendParameterBlock(&session, info);
        if (sErrorPortSession != 0) {
            s32 unused;
            ::svc<0x23, 0x1>(unused, sErrorPortSession);                    // CloseHandle
            sErrorPortSession = cInvalidHandle;
        }
    }
    if (info->mType != cType_OnlyLog) waitForever();
    leaveSection(sFatalErrorLock);
}
