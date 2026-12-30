#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndWaitForDspSync.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::setAdpcmCoefs(s32 channel, s16* coefs)
{
    mVoices[channel]->setAdpcmCoefs(coefs);
}

void nw::snd::internal::driver::MultiVoice::setSurroundPan(f32 pan)
{
    if (mSurroundPan != pan) {
        mSurroundPan = pan;
        mSyncFlags |= 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setBiquadFilter(u8 type, f32 value)
{
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    s32 isChanged = 0;
    u8 prevType = mBiquadFilterType;
    if (prevType != type) mBiquadFilterType = type;
    f32 biquadFilterValue = mBiquadFilterValue;
    if (prevType != type) isChanged = 1;
    if (biquadFilterValue != value) {
        mBiquadFilterValue = value;
    } else if (isChanged == 0) {
        return;
    }
    mSyncFlags |= 32;
}

// Decodes the samples before the start offset, only for the state that the decoder has there.
void nw::snd::internal::driver::MultiVoice::calcAdpcmContext(nn::snd::AdpcmContext* context, s16* coefs, u32 sampleNum, u8* data)
{
    s32 samples[7];
    s32 decodedNum = 0;
    u8* adpcmData = data;
    if ((s32)sampleNum != 0) {
        do {
            nn::snd::decodeAdpcm(adpcmData, (s16*)samples, coefs, context, 0xE);
            decodedNum += 0xE;
            adpcmData = &adpcmData[8];
        } while ((u32)decodedNum < sampleNum);
    }
}

void nw::snd::internal::driver::MultiVoice::setInterpolationType(s32 type)
{
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) {
            s32 voiceInterpolationType = 0;
            if (type != 0) {
                if (type == 1) {
                    voiceInterpolationType = 1;
                } else if (type == 2) {
                    voiceInterpolationType = 2;
                }
            }
            voice->setInterpolationType(voiceInterpolationType);
        }
    }
}
