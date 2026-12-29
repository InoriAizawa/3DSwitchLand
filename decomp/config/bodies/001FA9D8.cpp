static bool isBusUsed(const f32* volumes)
{
    for (s32 channel = 0; channel < 4; channel++) {
        if (bits(volumes[channel]) != 0) return true;
    }
    return false;
}

// Hands on what has changed, and says how much of the sound processor's time the voice takes now.
void nn::snd::VoiceImpl::sendParameter()
{
    enum {
        cDirtyFlag_Mix = 0x1,
        cDirtyFlag_Rate = 0x2,
        cDirtyFlag_FilterFlags = 0x4,
        cDirtyFlag_LowPass = 0x8,
        cDirtyFlag_Biquad = 0x10,
        cDirtyFlag_Interpolation = 0x20,
        cDirtyFlag_SyncCount = 0x8000,
    };
    enum { cInterpolationType_Polyphase = 0, cInterpolationType_Linear = 1, cInterpolationType_None = 2 };
    const f32 cDspSampleRate = 32728.0f;

    bool isCostChanged = false;
    if (mDirtyFlags & cDirtyFlag_Mix) {
        sendMix();
        isCostChanged = true;
    }
    if (mDirtyFlags & cDirtyFlag_Rate) {
        sDspInterface.setVoiceRate((u8)mId, mPitch * (mSampleRate * (1.0f / cDspSampleRate)));
        if (mInterpolationType == cInterpolationType_Polyphase) mDirtyFlags |= cDirtyFlag_Interpolation;
        isCostChanged = true;
    }
    if (mDirtyFlags & cDirtyFlag_FilterFlags) {
        sDspInterface.setVoiceFilterFlags((u8)mId, mFilterFlags);
        isCostChanged = true;
    }
    if (mDirtyFlags & cDirtyFlag_LowPass) sDspInterface.setVoiceLowPass((u8)mId, mLowPassCoefs.mB0, mLowPassCoefs.mA1);
    if (mDirtyFlags & cDirtyFlag_Biquad) {
        sDspInterface.setVoiceBiquad((u8)mId, mBiquadCoefs.mB0, mBiquadCoefs.mB1, mBiquadCoefs.mB2, mBiquadCoefs.mA1, mBiquadCoefs.mA2);
    }
    if (mDirtyFlags & cDirtyFlag_Interpolation) {
        s32 type = cInterpolationType_None;
        s32 polyphaseFilter = 1;
        if (mInterpolationType == cInterpolationType_Polyphase) {
            type = cInterpolationType_Polyphase;
            const f32 rate = mPitch * (mSampleRate * (1.0f / cDspSampleRate));
            if (rate * 3.0f > 4.0f) {
                polyphaseFilter = 0;
            } else if (rate <= 1.0f) {
                polyphaseFilter = 2;
            }
        } else if (mInterpolationType == cInterpolationType_Linear) {
            type = cInterpolationType_Linear;
        }
        sDspInterface.setVoiceInterpolation((u8)mId, type, polyphaseFilter);
        isCostChanged = true;
    }

    if (isCostChanged) {
        const s32 channel = (mFormat & 3) - 1;                              // the last one of the sound: 0 or 1
        const s32 encoding = mFormat >> 2 & 3;
        mDspCycles = 1400;
        mDspCycles = (u32)(mDspCycles + sSndCyclesPerRate[encoding][channel] * (mPitch * (mSampleRate * (1.0f / cDspSampleRate))));
        mDspCycles += sSndInterpolationCycles[mInterpolationType][channel];
        mDspCycles += sSndFilterCycles[mFilterFlags][channel];

        s32 busNum = 1;
        if (isBusUsed(mMix.mAuxBusA)) busNum++;
        if (isBusUsed(mMix.mAuxBusB)) busNum++;
        mDspCycles += busNum * 2200;
    }
    mDirtyFlags &= cDirtyFlag_SyncCount;
}
