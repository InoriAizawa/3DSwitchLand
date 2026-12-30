#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/DspVoiceConfig.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndVoiceMix.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::DspInterface::sendParameter()
{
    s32 v18;
    if (nn::dsp::isComponentLoaded()) {
        nn::snd::FxManager* fxManager = nn::snd::FxManager::getInstance();
        sVoiceManager.sendParameter();
        sVoiceManager.sendWaveBuffers();
        s32 masterCycles = sMasterSettings.getRequiredDspCycles();
        sVoiceManager.distributeCycles(fxManager->getRequiredDspCycles() + masterCycles);
        s32 v8 = (s32)((u8*)this + mReadSide * 8);
        s32* samplesA = (s32*)field<s32>(v8, 0x12F0);
        s32* samplesB = (s32*)field<s32>(v8, 0x12F4);
        if (mCallsAuxCallbacks) {
            sMasterSettings.callAuxCallback(0, samplesA);
            sMasterSettings.callAuxCallback(1, samplesB);
        }
        sMasterSettings.processAuxEffect(0, samplesA);
        sMasterSettings.processAuxEffect(1, samplesB);
        *mFrameCounters[mWriteSide] = mFrameId;
        mFrameId++;
        s32 signalResult = ::svc<0x18, 0x1>(v18, mSemaphoreEvent);
        if ((s32)((u32)signalResult >> 0x1F) != 0) nn::err::handleFailedResult(signalResult);
        mWriteSide = mFrameId & 1;
    }
}

bool nn::snd::DspInterface::setVoiceMix(s32 voice, nn::snd::MixParam* mix)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        copy<4>(&voiceConfigs->mMix, mix);
        copy<4>((void*)voiceConfigs->mMix.mAuxBusA, (void*)mix->mAuxBusA);
        copy<4>((void*)voiceConfigs->mMix.mAuxBusB, (void*)mix->mAuxBusB);
        voiceConfigs->mDirtyFlags |= 0xE000000;
        isAvailable = true;
    }
    return isAvailable;
}

bool nn::snd::DspInterface::setVoiceInterpolation(s32 voice, u8 type, u8 polyphaseFilter)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mInterpolationType = type;
        if (type == 0) voiceConfigs->mPolyphaseFilter = polyphaseFilter;
        voiceConfigs->mDirtyFlags |= 0x20000;
        isAvailable = true;
    }
    return isAvailable;
}

void nn::snd::DspInterface::updateStatus()
{
    if (nn::dsp::isComponentLoaded() && mIsInitialized) {
        s32 isSynced = 1;
        u16 frameCounters = *mFrameCounters[(isSynced & ~mFrameId)];
        if (frameCounters == 0) {
            isSynced = 0;
        } else {
            s32 v2 = (frameCounters + 1) * 0x10000;
            mFrameId = (u32)v2 >> 16;
            if ((s32)((u32)v2 >> 16) == 0) mFrameId = 2;
            mReadSide = mFrameId & 1;
        }
        if (isSynced != 0) {
            for (s32 i = 0; i < 0x18; i++) {
                u16 readSide = mReadSide;
                sVoiceManager.updateStatus(i, mVoiceStatuses[readSide][(u8)i]);
            }
            sVoiceManager.setDspDebugInfo(mDebugInfos[mReadSide]);
            nn::snd::OutputCapture* outputCapture = mOutputCapture;
            if (outputCapture && outputCapture->mIsCapturing) outputCapture->append((void*)mFinalSamples[mReadSide], 0xA0);
            sMasterSettings.updateDroppedFrameCount();
        }
    }
}

bool nn::snd::DspInterface::setVoiceRate(s32 voice, f32 rate)
{
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        s32 configIndex = mFrameId & 1;
        nn::snd::DspVoiceConfig* voiceConfigs = mVoiceConfigs[configIndex][voice];
        voiceConfigs->mRate = rate;
        voiceConfigs->mDirtyFlags |= 0x40000;
        isAvailable = true;
    }
    return isAvailable;
}
