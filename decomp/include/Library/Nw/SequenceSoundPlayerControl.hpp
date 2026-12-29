#pragma once

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SequenceMute.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class NoteOnInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// 0xfc bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundPlayer : public nw::snd::internal::driver::BasicSoundPlayer, public nw::snd::internal::driver::DisposeCallback, public nw::snd::internal::driver::SoundThreadPlayerCallback
{
public:
    SequenceSoundPlayer(); // 002C6B70
    virtual void initialize(); // 002C5F28 v08
    virtual void finalize(); // 002C6914 v0C
    virtual void start(); // 002C685C v10
    virtual void stop(); // 002C6234 v14
    virtual void pause(bool isPaused); // 002C6738 v18
    virtual void invalidateData(void* start, void* end); // v1C
    virtual void vf20(); // 002C636C v20
    virtual void onUpdateFrame(); // v24
    virtual void onShutdown(); // v28
    void finishPlayer(); // 002C6238
    nw::snd::internal::driver::SequenceTrack* getPlayerTrack(s32 trackNo); // 003407C0
    s16* getVariablePtr(s32 varNo); // 00214920
    nw::snd::internal::driver::SequenceTrack* getTrack(s32 trackNo); // 002C6340
    void callUserProc(u16 procId, nw::snd::internal::driver::SequenceTrack* track); // 002C6688
    void setTrackParam(u32 trackFlags, s32 func, s32 adjust, f32 value); // 00228CA0
    void setPlayerHeapDataManager(nw::snd::internal::PlayerHeapDataManager* playerHeapDataManager); // 002C666C
    void updateTick(); // 002C5FF8
    void skipTick(); // 002C6958
    void setTrackPan(u32 trackFlags, f32 pan); // 002C621C
    void setTrackMute(u32 trackFlags, SequenceMute mute); // 002C62AC
    void setTrackPitch(u32 trackFlags, f32 pitch); // 002C6328
    void setTrackVolume(u32 trackFlags, f32 volume); // 002C6354
    void setup(nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator, u32 allocTrackFlags, nw::snd::internal::SequenceNoteOnCallback* noteOnCallback); // 002C6780
    nw::snd::internal::driver::Channel* noteOn(s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info); // 002C687C
    void prepare(void* sequenceData, s32 offset, void** bankFiles, s32 bankCount, bool isPrepared); // 002C68A4
    void setTrackLpfFreq(u32 trackFlags, f32 freq); // 002C6370
    void setTrackSilence(u32 trackFlags, bool isSilence, s32 fadeTime); // 002C6388
    void setLocalVariable(s32 varNo, s16 value); // 002C640C
    void setTrackModDepth(u32 trackFlags, f32 depth); // 002C6418
    void setTrackModSpeed(u32 trackFlags, f32 speed); // 002C6430
    void setTrackPanRange(u32 trackFlags, f32 range); // 002C6448
    static void setGlobalVariable(s32 varNo, s16 value); // 002C6460
    bool setTrackBankIndex(u32 trackFlags, s32 bankIndex); // 002C6474
    void setTrackTranspose(u32 trackFlags, s8 transpose); // 002C6508
    void setTrackSurroundPan(u32 trackFlags, f32 pan); // 002C6588
    void setTrackBiquadFilter(u32 trackFlags, s32 type, f32 value); // 002C65A0
    void setTrackVelocityRange(u32 trackFlags, f32 range); // 002C6630
    void setUserProcCallback(void* callback, s32 callbackArg); // 002C667C
    void skip(s32 offsetType, s32 offset); // 002C66F8

    nw::ut::internal::LinkListNode mCallbackLink; // 50
    bool mIsReleasePriorityFix; // 58
    bool mIsPrepared; // 59
    u8 unk5A[0x2];
    f32 mPanRange; // 5C
    f32 mTempoRatio; // 60
    f32 mTickFraction; // 64
    s32 mSkipTickCounter; // 68
    f32 mSkipTimeCounter; // 6C
    u8 mMainVolume; // 70
    u8 mChannelPriority; // 71
    u8 mTimebase; // 72
    u8 unk73[0x1];
    u16 mTempo; // 74
    u8 unk76[0x2];
    nw::snd::internal::SequenceNoteOnCallback* mNoteOnCallback; // 78
    nw::snd::internal::driver::MmlSequenceTrackAllocator* mTrackAllocator; // 7C
    void* mUserProcCallback; // 80
    s32 mUserProcArg; // 84
    nw::snd::internal::driver::SequenceTrack* mTracks[16]; // 88
    s16 mLocalVariables[16]; // C8
    u32 mTickCounter; // E8
    void* mBankFiles[4]; // EC
};
