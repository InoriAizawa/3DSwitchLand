#pragma once

#include "Library/Nn/BiquadFilterCoefs.hpp"
#include "Library/Nn/LowPassFilterCoefs.hpp"
#include "Library/Nn/SndVoiceMix.hpp"
#include "Library/Nn/SndVoiceState.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class DspVoiceStatus; } }
namespace nn { namespace snd { class Voice; } }
namespace nn { namespace snd { class VoiceImpl; } }
namespace nn { namespace snd { class WaveBuffer; } }

// What the DSP says about a voice. The low byte of mFlags is whether it plays, the high byte whether it went on to another buffer.
// 0xc bytes, as far as is known
class nn::snd::DspVoiceStatus
{
public:
    u16 mFlags; // 0
    s16 mSyncCount; // 2
    s32 mPlayPosition; // 4
    u16 mCurrentBufferId; // 8
    u16 mLastBufferId; // A
};

// One of the DSP's 24 voices, as the program sets it.
// 0x6c bytes, as far as is known
class nn::snd::Voice
{
public:
    Voice(s32 id); // 001F82CC
    void initialize(); // 001F80DC
    void setPriority(s32 priority); // 001F81AC
    void enableBiquadFilter(bool isEnabled); // 001F81F4
    void setLowPassFreq(s32 freq); // 001F8218
    void setPitch(f32 pitch); // 001F82A4
    void setMix(nn::snd::MixParam* mix); // 001FA844
    void setAdpcmCoefs(s16* coefs); // 001FADF4
    void enableLowPassFilter(bool isEnabled); // 001FAE18
    void setSampleRate(s32 rate); // 001FAE50
    void setChannelNum(s32 num); // 001FB084
    void setSampleFormat(s32 format); // 001FB0A4
    void setFrontBypass(bool isBypassed); // 001FB1BC
    void setInterpolationType(u8 type); // 001FB1D8
    void setBiquadFilterCoefs(nn::snd::BiquadFilterCoefs* coefs); // 001FB22C
    void setState(SndVoiceState state); // 001FB2C4
    void setVolume(f32 volume); // 001FB35C
    void appendWaveBuffer(nn::snd::WaveBuffer* buffer, s32 unused1, s32 unused2); // 001FB0C8
    s32 getPlayPosition(); // 00338678

    s32 mId; // 0
    SndVoiceState mState; // 4
    u8 mInterpolationType; // 5
    u8 unk6[0x1];
    u8 mFilterFlags; // 7
    nn::snd::LowPassFilterCoefs mLowPassCoefs; // 8
    nn::snd::BiquadFilterCoefs mBiquadCoefs; // C
    u8 unk16[0x2];
    s32 mSampleRate; // 18
    f32 mPitch; // 1C
    s32 mPriority; // 20
    nn::snd::Voice* mPrev; // 24
    nn::snd::Voice* mNext; // 28
    s32 mCallback; // 2C
    s32 mCallbackArg; // 30
    nn::snd::MixParam mMix; // 34
    f32 mVolume; // 64
    nn::snd::VoiceImpl* mImpl; // 68
};
