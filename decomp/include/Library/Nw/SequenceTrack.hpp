#pragma once

#include "Library/Nw/Channel.hpp"
#include "Library/Nw/LfoTarget.hpp"
#include "Library/Nw/SequenceCallStack.hpp"
#include "Library/Nw/SequenceMute.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// The table of nw::snd::internal::driver::SequenceTrack, whose name stands at another struct.
// 0xc8 bytes, as far as is known
class nw::snd::internal::driver::SequenceTrack
{
public:
    SequenceTrack(); // 002C3148
    virtual ~SequenceTrack(); // 002C31CC v00
    virtual bool parse(bool isNoteOn) = 0; // v08
    void updateChannelParam(); // 0022942C
    void initParam(); // 002C2FF8
    s16 getVariable(s32 varNo); // 0034062C
    s16* getVariablePtr(s32 varNo); // 00228C8C
    void setSequenceData(void* sequenceData, s32 offset); // 002C2808
    void open(); // 002C2BDC
    nw::snd::internal::driver::Channel* noteOn(s32 key, s32 velocity, s32 length, bool isTie); // 002C2BF8
    void setMute(SequenceMute mute); // 002C2F18
    void close(); // 00228D20
    void releaseAllChannels(s32 release); // 002C2A98
    void freeAllChannels(); // 002C29E0
    void setVolume(f32 volume); // 002C3140
    void setLpfFreq(f32 freq); // 002C2800
    void setSilence(bool isSilence, s32 fadeTime); // 002C2818
    void setModDepth(f32 depth); // 002C28B8
    void setModSpeed(f32 speed); // 002C28C0
    void setPanRange(f32 range); // 002C28C8
    void setBankIndex(s32 bankIndex); // 002C28D0
    void setTranspose(s8 transpose); // 002C28D8
    void setSurroundPan(f32 pan); // 002C2A14
    void pauseAllChannels(bool isPaused); // 002C2A1C
    void setBiquadFilter(s32 type, f32 value); // 002C2A70
    void setVariable(s32 varNo, s32 value); // 002C2A7C
    void setVelocityRange(f32 range); // 002C2A88
    void setPan(f32 pan); // 002C2F10
    void setPitch(f32 pitch); // 002C2FF0
    s32 parseNextTick(bool isNoteOn); // 002C28E0
    void updateChannelLength(); // 002C2B60
    static void channelCallback(nw::snd::internal::driver::Channel* channel, s32 status, nw::snd::internal::driver::SequenceTrack* track); // 002C2AF0

    u8 mTrackNo; // 4
    bool mIsOpened; // 5
    u8 unk6[0x2];
    f32 mExtVolume; // 8
    f32 mExtPitch; // C
    f32 mExtPan; // 10
    f32 mExtSurroundPan; // 14
    f32 mPanRange; // 18
    u8* mBaseAddress; // 1C
    u8* mCurrentAddress; // 20
    bool mIsConditionTrue; // 24
    bool mIsNoteWait; // 25
    bool mIsTie; // 26
    bool mIsMonophonic; // 27
    nw::snd::internal::driver::SequenceCallStack mCallStack[3]; // 28
    u8 mCallStackDepth; // 40
    bool mIsFrontBypass; // 41
    u8 unk42[0x2];
    s32 mWait; // 44
    bool mIsMute; // 48
    bool mIsSilence; // 49
    bool mIsNoteFinishWait; // 4A
    bool mIsPortamento; // 4B
    bool mIsDamper; // 4C
    u8 mBankIndex; // 4D
    u8 unk4E[0x2];
    s32 mProgramNo; // 50
    nw::snd::internal::CurveLfoParam mLfoParam; // 54
    LfoTarget mLfoTarget; // 64
    u8 unk65[0x3];
    f32 mSweepPitch; // 68
    u8 mVolumeOrigin; // 6C
    u8 mVolumeTarget; // 6D
    s16 mVolumeFrame; // 6E
    s16 mVolumeCounter; // 70
    s8 mPanOrigin; // 72
    s8 mPanTarget; // 73
    s16 mPanFrame; // 74
    s16 mPanCounter; // 76
    s8 mSurroundPanOrigin; // 78
    s8 mSurroundPanTarget; // 79
    s16 mSurroundPanFrame; // 7A
    s16 mSurroundPanCounter; // 7C
    s8 mPitchBendOrigin; // 7E
    s8 mPitchBendTarget; // 7F
    s16 mPitchBendFrame; // 80
    s16 mPitchBendCounter; // 82
    u8 mVolume2; // 84
    u8 mVelocityRange; // 85
    u8 mBendRange; // 86
    s8 mInitPan; // 87
    s8 mTranspose; // 88
    u8 mPriority; // 89
    u8 mPortamentoKey; // 8A
    u8 mPortamentoTime; // 8B
    u8 mAttack; // 8C
    u8 mDecay; // 8D
    u8 mSustain; // 8E
    u8 mRelease; // 8F
    s16 mEnvelopeHold; // 90
    u8 mMainSend; // 92
    u8 mFxSends[2]; // 93
    u8 mBiquadFilterType; // 95
    u8 unk96[0x2];
    f32 mLpfFreq; // 98
    f32 mBiquadFilterValue; // 9C
    s16 mVariables[16]; // A0
    nw::snd::internal::driver::SequenceSoundPlayer* mPlayer; // C0
    nw::snd::internal::driver::Channel* mChannelList; // C4
};
