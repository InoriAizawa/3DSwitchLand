#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

namespace al { class Se; }
namespace al { class SeUpdater; }
namespace al { class SoundControlParam; }
namespace al { class SoundEmitter; }
namespace al { class SoundProperty; }
namespace al { class SoundVolumeControl; }
namespace nw { namespace snd { class SoundStartInfo; } }
namespace sead { class SoundHandle; }

// A sound effect that is being played.
// 0x5c bytes
class al::Se
{
public:
    Se(s32 maxVolumeControlNum); // 001C282C
    virtual void setStartInfo(nw::snd::SoundStartInfo* startInfo); // v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void updateVolume(); // 001C9DB4 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual al::SoundControlParam* getParamConst(); // 003325E8 v10
    virtual void setChanged(); // 001C9DD4 v14
    virtual al::SoundVolumeControl* getVolumeControl(); // 00330610 v18
    virtual void reset(); // 001C2380 v1C
    virtual bool isFree(); // 0033065C v20
    virtual bool isFinished(); // 00330670 v24
    virtual bool isPlaying(); // 00330628 v28
    virtual void startSound(); // 001C2454 v2C
    virtual void updateSound(); // 001C269C v30
    virtual s32 getPlayedFrame(); // 003359D8 v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual bool isStarted(); // 003306EC v3C
    virtual bool isWaitingForStart(); // 00330638 v40
    virtual al::SoundProperty* getProperty(); // 00330618 v44
    virtual sead::SoundHandle* getSoundHandle(); // 00330620 v48
    virtual bool isHold(); // 00330608 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 getPlayerId(); // 00330654 v54
    virtual s32 getSeId(); // 003305F0 v58
    void updateHandle(bool isForce); // 001C2498
    void start(void* emitterSource, s32 seId, al::SoundProperty* property, s32 holdFrames, sead::PtrArrayImpl* volumeControls); // 001C25E4
    void update(); // 001C25D0
    void stop(s32 fadeFrames); // 00244908
    s32 getPriority(); // 003305F8
    void removeVolumeControl(al::SoundVolumeControl* control); // 001BB68C
    void stopByLimit(); // 001C232C
    void addVolumeControl(al::SoundVolumeControl* control); // 0025581C

    sead::ListNode mListNode; // 4
    al::Se* mListData; // C
    sead::ListImpl* mList; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    sead::SoundHandle* mSoundHandle; // 20
    al::SoundEmitter* mEmitter; // 24
    nw::snd::SoundStartInfo* mStartInfo; // 28
    s32 mSeId; // 2C
    s32 mPlayerId; // 30
    al::SoundProperty* mProperty; // 34
    bool mIsStarted; // 38
    u8 unk39[0x3];
    s32 mHoldFrames; // 3C
    bool mIsHold; // 40
    bool mIsPauseByOwner; // 41
    bool mIsOwnerStopped; // 42
    bool mIsStoppedByLimit; // 43
    al::SoundVolumeControl* mVolumeControl; // 44
    al::SeUpdater* mUpdater; // 48
    s32 mVariableTrackNo; // 4C
    s32 mVariableNo; // 50
    s16 mVariableValue; // 54
    u8 unk56[0x2];
    f32 mTempoRatio; // 58
};
