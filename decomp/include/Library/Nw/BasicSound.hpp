#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundPauseState.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class ExternalSoundPlayer; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// nw::snd::internal::BasicSound: what the sequence, wave and stream sounds have in common. Its mId counts the updates since the start.
// 0xf4 bytes, as far as is known
class nw::snd::internal::BasicSound
{
public:
    BasicSound(); // 0022A7C0
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033E45C v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void initialize(); // 0022A9DC v0C
    virtual void finalize(); // 0022A86C v10
    virtual bool isPrepared() = 0; // v14
    virtual bool isAttachedTempSpecialHandle() = 0; // v18
    virtual void detachTempSpecialHandle() = 0; // v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer() = 0; // v20
    virtual void onUpdatePlayerPriority(); // 002BD914 v24
    virtual void updateMoveValue(); // 002BD82C v28
    virtual void updateParam(); // 002BD5A4 v2C
    void startPrepared(); // 0023F920
    void pause(bool isPause, s32 fadeFrames); // 0023F5E0
    bool isPause(); // 0023F908
    void stop(s32 fadeFrames); // 0022B5DC
    void setFxSend(s32 auxBus, f32 send); // 00242D0C
    void setPitch(f32 pitch); // 002BDD54
    void setLpfFreq(f32 lpfFreq); // 002BD59C
    void setAmbientInfo(nw::snd::internal::AmbientInfo* info); // 0022ABB8
    void setPriority(s32 priority, s32 ambientPriority); // 0022AC04
    void setInitialVolume(f32 volume); // 0022AC20
    void setPanCurve(s32 panCurve); // 0022AEC8
    void setPanMode(s32 panMode); // 0022B180
    void setFrontBypass(bool isFrontBypass); // 002BD7D4
    void setPlayerPriority(s32 priority); // 002BD8B0
    static s32 getAmbientPriority(nw::snd::internal::AmbientInfo* info, u32 soundId); // 002BD8E0
    void detachGeneralHandle(); // 002BD90C
    bool isAttachedGeneralHandle(); // 002BD920
    void detachPlayerHeap(); // 002BD858
    void detachExternalSoundPlayer(); // 00229988
    void detachSoundActor(); // 002BD864
    void update(); // 002BD940
    void detachTempGeneralHandle(); // 002BD918
    bool isAttachedTempGeneralHandle(); // 002BD930
    void setVolume(s32 fadeFrames, f32 volume); // 002BDD5C

    nw::snd::internal::PlayerHeap* mPlayerHeap; // 4
    nw::snd::SoundHandle* mGeneralHandle; // 8
    nw::snd::SoundHandle* mTempGeneralHandle; // C
    nw::snd::SoundPlayer* mSoundPlayer; // 10
    nw::snd::SoundActor* mSoundActor; // 14
    nw::snd::internal::ExternalSoundPlayer* mExternalSoundPlayer; // 18
    nw::snd::internal::AmbientInfo mAmbientInfo; // 1C
    f32 mAmbientVolume; // 30
    f32 mAmbientPitch; // 34
    f32 mAmbientPan; // 38
    f32 mAmbientSurroundPan; // 3C
    f32 mAmbientFxSend; // 40
    f32 mAmbientLpfFreq; // 44
    f32 mAmbientBiquadFilterValue; // 48
    s32 mAmbientBiquadFilterType; // 4C
    s32 mAmbientPriority; // 50
    s32 mAmbientUserData; // 54
    f32 mActorVolume; // 58
    f32 mActorPitch; // 5C
    f32 mActorPan; // 60
    f32 mFadeVolumeOrigin; // 64
    f32 mFadeVolumeTarget; // 68
    s32 mFadeVolumeFrame; // 6C
    s32 mFadeVolumeCounter; // 70
    f32 mPauseFadeOrigin; // 74
    f32 mPauseFadeTarget; // 78
    s32 mPauseFadeFrame; // 7C
    s32 mPauseFadeCounter; // 80
    bool mIsInitialized; // 84
    bool mIsStart; // 85
    bool mIsStarted; // 86
    bool mIsAutoStop; // 87
    bool mIsFadeOut; // 88
    bool mIsPlayerAvailable; // 89
    u8 mPlayerState; // 8A
    SoundPauseState mPauseState; // 8B
    bool mIsUnpause; // 8C
    u8 unk8D[0x3];
    s32 mAutoStopCounter; // 90
    u32 mUpdateCounter; // 94
    u8 mPriority; // 98
    u8 mBiquadFilterType; // 99
    u8 unk9A[0x2];
    s32 mSoundId; // 9C
    f32 mVolumeOrigin; // A0
    f32 mVolumeTarget; // A4
    s32 mVolumeFrame; // A8
    s32 mVolumeCounter; // AC
    f32 mInitialVolume; // B0
    f32 mPanOffset; // B4
    f32 mPitch; // B8
    f32 mLpfFreq; // BC
    f32 mBiquadFilterValue; // C0
    f32 mMainSend; // C4
    f32 mFxSends[2]; // C8
    f32 mSurroundPan; // D0
    nw::ut::internal::LinkListNode mInstanceLink; // D4
    nw::ut::internal::LinkListNode mPlayerLink; // DC
    nw::ut::internal::LinkListNode mPriorityLink; // E4
    nw::ut::internal::LinkListNode mExternalPlayerLink; // EC
};
