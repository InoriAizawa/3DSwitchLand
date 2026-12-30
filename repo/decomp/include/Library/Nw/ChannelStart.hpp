#pragma once

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/ChannelDisposer.hpp"
#include "Library/Nw/LfoTarget.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }

// One sound of a sequence or wave sound that is being played: envelope, vibrato and what the track sets.
// 0x144 bytes, as far as is known
class nw::snd::internal::driver::Channel
{
public:
    void update(bool isPeriodic); // 002C8278
    nw::snd::internal::driver::Channel* construct(); // 002C88C4
    nw::snd::internal::driver::Channel* destruct(); // 002C8960
    void stop(); // 002292F8
    static void voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::Channel* channel); // 002289C0
    void noteOff(); // 00229374
    void clearCallback(); // 0022973C
    void updateSweep(s32 count); // 002C7EC0
    void release(); // 002C85B4
    void setSweepParam(f32 pitch, s32 length, bool isAuto); // 002C7F60
    static nw::snd::internal::driver::Channel* alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg); // 002C7EE0
    void setBiquadFilter(s32 type, f32 value); // 002C7F78
    void appendWaveBuffers(const nw::snd::internal::WaveInfo& waveInfo, u32 startOffset); // 002C7F84
    void start(const nw::snd::internal::WaveInfo& waveInfo, s32 length, u32 startOffset); // 002C81E8
    void initParam(s32 callback, s32 callbackArg); // 002C876C

    nn::snd::WaveBuffer mWaveBuffers[4]; // 0
    nn::snd::AdpcmContext mAdpcmContexts[2]; // 60
    nn::snd::AdpcmContext mAdpcmLoopContexts[2]; // 6C
    s32 mLoopStartFrame; // 78
    bool mIsLoop; // 7C
    u8 unk7D[0x3];
    nw::snd::internal::driver::ChannelDisposer mDisposer; // 80
    nw::snd::internal::EnvGenerator mEnvelope; // 90
    nw::snd::internal::CurveLfo mLfo; // AC
    LfoTarget mLfoTarget; // C4
    bool mIsPaused; // C5
    bool mIsActive; // C6
    bool mIsAllocated; // C7
    bool mIsAutoSweep; // C8
    bool mIsReleasePriorityFix; // C9
    bool mIsIgnoreNoteOff; // CA
    u8 mBiquadFilterType; // CB
    f32 mUserVolume; // CC
    f32 mUserPitchRatio; // D0
    f32 mUserPan; // D4
    f32 mUserSurroundPan; // D8
    f32 mUserLowPassFreq; // DC
    f32 mBiquadFilterValue; // E0
    f32 mUserMainSend; // E4
    f32 mUserFxSends[2]; // E8
    f32 mUserPitch; // F0
    f32 mSweepPitch; // F4
    s32 mSweepCounter; // F8
    s32 mSweepLength; // FC
    f32 mInitVolume; // 100
    f32 mInitPan; // 104
    f32 mInitSurroundPan; // 108
    f32 mTune; // 10C
    u8 mSilenceVolumeFrom; // 110
    u8 mSilenceVolumeTo; // 111
    u16 mSilenceFrames; // 112
    u16 mSilenceCounter; // 114
    u8 unk116[0x2];
    f32 mCent; // 118
    f32 mCentPitch; // 11C
    s32 mLength; // 120
    u8 mPanMode; // 124
    u8 mPanCurve; // 125
    u8 mKey; // 126
    u8 mOriginalKey; // 127
    u8 mKeyGroup; // 128
    u8 mInterpolationType; // 129
    u8 unk12A[0x2];
    s32 mCallback; // 12C
    s32 mCallbackArg; // 130
    nw::snd::internal::driver::MultiVoice* mVoice; // 134
    nw::snd::internal::driver::Channel* mNext; // 138
    nw::ut::internal::LinkListNode mLink; // 13C
};
