#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndVoiceMix.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::updateMix()
{
    nn::snd::MixParam mixParam;
    for (s32 channel = 0; mVoiceNum > channel; channel++) {
        nn::snd::Voice* voices = mVoices[channel];
        if (voices) {
            calcMix(channel, &mixParam);
            voices->setMix(&mixParam);
        }
    }
}

void nw::snd::internal::driver::MultiVoice::setPitch(f32 pitch)
{
    if (mPitch != pitch) {
        mPitch = pitch;
        mSyncFlags |= 4;
    }
}

void nw::snd::internal::driver::MultiVoice::setFxSend(s32 bus, f32 send)
{
    nn::snd::Voice** busBase = &mVoices[bus];
    if (send < 0.0f) send = 0.0f;
    if (flt((s32)busBase[18]) != send) {
        (f32&)busBase[18] = send;
        mSyncFlags |= 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setVolume(f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    if (mVolume != volume) {
        mVolume = volume;
        mSyncFlags |= 64;
    }
}
