#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/StreamHeaderLoadTask.hpp"
#include "Types.hpp"

struct S_003409B8_0;
namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class MixParam; } }
namespace nn { namespace snd { class Voice; } }
namespace nn { namespace snd { class WaveBuffer; } }
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamChannel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamTrack; } } } }

// One or two DSP voices that play one mono or stereo sound. mSyncFlags is what has to be sent: 1 start, 2 pause, 4 pitch, 8 mix, 10 low-pass, 20 biquad, 40 volume.
// 0x60 bytes, as far as is known
class nw::snd::internal::driver::MultiVoice
{
public:
    void free(); // 00229750
    void stop(); // 002297B8
    void updateStatus(); // 002C7334
    void updateVoicePriority(); // 002C74EC
    static void singleVoiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice); // 002C7530
    static void voiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice); // 002C7580
    void calc(); // 002C7668
    bool alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg); // 002C792C
    void update(); // 002C7AD4
    void updateMix(); // 002C7D10
    void setPitch(f32 pitch); // 002C7DCC
    void setFxSend(s32 bus, f32 send); // 002C7DF0
    void setVolume(f32 volume); // 002C7E2C
    void construct(); // 002C7E64
    nw::snd::internal::driver::MultiVoice* destruct(); // 002C7E94
    void setPan(f32 pan); // 00228D8C
    void setSurroundPan(f32 pan); // 002C73A4
    void setBiquadFilter(u8 type, f32 value); // 002C73C8
    void setLowPassFreq(f32 freq); // 002C6EDC
    void setMainSend(f32 send); // 002C6F20
    void setPriority(s32 priority); // 002C6F84
    void appendWaveBuffer(s32 channel, nn::snd::WaveBuffer* buffer, bool isLast); // 002291B8
    void setFrontBypass(bool isFrontBypass); // 0022920C
    void pause(bool isPaused); // 0022971C
    s32 getSampleFormat(); // 003409E0
    bool isPlaying(); // 003409B8
    void setup(const nw::snd::internal::WaveInfo& waveInfo); // 002C6DB8
    void setPanMode(u8 panMode); // 002C6F00
    void setPanCurve(u8 panCurve); // 002C6F64
    void calcMix(s32 channel, nn::snd::MixParam* mix); // 002C6FDC
    void setAdpcmCoefs(s32 channel, s16* coefs); // 002C7398
    static void calcAdpcmContext(nn::snd::AdpcmContext* context, s16* coefs, u32 sampleNum, u8* data); // 002C7434
    void setInterpolationType(s32 type); // 002C7488
    void start(); // 002C7AB4
    s32 getCurrentPlayingSample(); // 003409A4

    nn::snd::Voice* mVoices[2]; // 0
    s32 mVoiceNum; // 8
    s32 mCallback; // C
    s32 mCallbackArg; // 10
    bool mIsActive; // 14
    bool mIsStarting; // 15
    bool mIsStarted; // 16
    bool mIsPaused; // 17
    bool mIsPausing; // 18
    u8 unk19[0x1];
    bool mIsInitializing; // 1A
    bool mIsAllocFailed; // 1B
    nn::snd::WaveBuffer* mLastWaveBuffer; // 1C
    u16 mSyncFlags; // 20
    u8 mBiquadFilterType; // 22
    u8 unk23[0x1];
    f32 mVolume; // 24
    f32 mPitch; // 28
    u8 mPanMode; // 2C
    u8 mPanCurve; // 2D
    u8 unk2E[0x2];
    f32 mPan; // 30
    f32 mSurroundPan; // 34
    f32 mLowPassFreq; // 38
    f32 mBiquadFilterValue; // 3C
    s32 mPriority; // 40
    f32 mMainSend; // 44
    f32 mFxSends[2]; // 48
    u8 mSampleFormat; // 50
    u8 unk51[0x7];
    nw::ut::internal::LinkListNode mLink; // 58
};

// 0x5 bytes, as far as is known
struct S_003409B8_0
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x20 bytes, as far as is known
class nw::snd::internal::driver::StreamTrack
{
public:
    bool mIsActive; // 0
    u8 unk1[0x3];
    nw::snd::internal::driver::StreamChannel* mChannels[2]; // 4
    nw::snd::internal::driver::StreamTrackInfo mInfo; // C
    u8 unk11[0x3];
    f32 mUserVolume; // 14
    f32 mUserPan; // 18
    f32 mUserSurroundPan; // 1C
};

extern u8 data_003EF04C;
