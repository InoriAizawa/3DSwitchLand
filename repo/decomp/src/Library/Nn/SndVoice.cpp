#include "Library/Nn/SndVoice.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::Voice::setPriority(s32 priority)
{
    if (priority > 0x7FFF) priority = 0x7FFF;
    if (priority < 0) priority = 0;
    if (priority == 0x7FFF || mPriority == 0x7FFF) return;
    mPriority = priority;
    sVoiceManager.changePriority(this, priority);
}

void nn::snd::Voice::enableBiquadFilter(bool isEnabled)
{
    u8 filterFlags = mFilterFlags;
    mFilterFlags = !isEnabled ? filterFlags & ~2 : filterFlags | 2;
    mImpl->setFilterFlags(mFilterFlags);
}

void nn::snd::Voice::setLowPassFreq(s32 freq)
{
    if ((u32)freq > 0x3E80) freq = 0x3E80;
    f32 cosTerm = 2.0f - nn::math::CosFIdx((f32)(u32)freq * 0.008f);
    f32 feedback = __builtin_sqrtf(cosTerm * cosTerm - 1.0f) - cosTerm;
    mLowPassCoefs.mB0 = toInt((feedback + 1.0f) * 32768.0f);
    mLowPassCoefs.mA1 = -toInt(feedback * 32768.0f);
    mImpl->setLowPassFilterCoefs(&mLowPassCoefs);
}

void nn::snd::Voice::setPitch(f32 pitch)
{
    f32 clampedPitch = 0.0f;
    if (pitch >= clampedPitch) clampedPitch = pitch;
    mPitch = clampedPitch;
    mImpl->setPitch(pitch);
}

nn::snd::Voice::Voice(s32 id)
{
    mId = id;
    mMix.mAuxBusB[0] = 0.0f;
    mMix.mAuxBusA[0] = 0.0f;
    mMix.mMainBus[0] = 0.0f;
    mMix.mAuxBusB[1] = 0.0f;
    mMix.mAuxBusA[1] = 0.0f;
    mMix.mMainBus[1] = 0.0f;
    mMix.mAuxBusB[2] = 0.0f;
    mMix.mAuxBusA[2] = 0.0f;
    mMix.mMainBus[2] = 0.0f;
    mMix.mAuxBusB[3] = 0.0f;
    mMix.mAuxBusA[3] = 0.0f;
    mMix.mMainBus[3] = 0.0f;
}

s32 nn::snd::DspInterface::initialize(bool isWakeUp)
{
    nn::Handle handle;
    s32 semaphoreEvent;
    s32 result;
    s32 v23;
    s32 v13;
    if (nn::dsp::isComponentLoaded()) {
        result = 0;
        if (!mIsInitialized) {
            s32 v2 = result;
            handle.mValue = result;
            s32 createResult = nn::svc::CreateEvent(&handle, 1);
            if ((s32)((u32)createResult >> 0x1F) == 0) {
                createResult = 0;
                mInterruptEvent = handle.mValue;
            }
            if ((s32)((u32)createResult >> 0x1F) != 0) nn::err::handleFailedResult(createResult);
            s32 registerResult = nn::dsp::registerInterruptEvent(mInterruptEvent, 2, 2);
            if ((registerResult & (s32)0x80000000) < 0) {
                s32 interruptEvent = mInterruptEvent;
                if (interruptEvent != 0) {
                    s32 v22 = ::svc<0x23, 0x1>(v23, interruptEvent);
                    mInterruptEvent = v2;
                }
                return registerResult;
            }
            semaphoreEvent = v2;
            result = nn::dsp::getSemaphoreEvent(&semaphoreEvent);
            if ((s32)((u32)result >> 0x1F) == 0) {
                s32 newSemaphoreEvent = semaphoreEvent;
                if (newSemaphoreEvent != 0) {
                    mSemaphoreEvent = newSemaphoreEvent;
                    nn::dsp::setSemaphoreMask(0x2000);
                    do {
                        s32 v12 = ldrex((s32)&mLock);
                        v13 = strex(1, (s32)&mLock);
                    } while (v13 != 0);
                    mLock.mOwner = v2;
                    mLock.mLockCount = v2;
                    setUpSharedMemory(isWakeUp, v13, &mLock);
                    if (!isWakeUp) {
                        mCallsAuxCallbacks = true;
                        mOutputCapture = (nn::snd::OutputCapture*)v2;
                    } else {
                        sVoiceManager.resendParameter();
                        sDspMasterSettings.resendParameter();
                        nn::snd::FxManager::getInstance();
                        nn::snd::sendFxConfigs(nn::snd::getFxConfigs());
                    }
                    return v2;
                }
            }
        }
    } else {
        result = (s32)(s32)0xC8A0A801;
    }
    return result;
}
