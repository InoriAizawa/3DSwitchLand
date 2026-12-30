#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class BgmBeatCounter; }
namespace al { class BgmLinePlayer; }
namespace al { class BgmPlayParam; }
namespace al { class BgmPlayParamList; }
namespace al { class BgmTrackCtrl; }
namespace nw { namespace snd { class SoundHandle; } }

// This is al::BgmLinePlayer, with its table.
// 0x34 bytes
class al::BgmLinePlayer
{
public:
    virtual void vf00() {}
    BgmLinePlayer(); // 00250A98
    void startPrepared(); // 001E9104
    void applyParam(); // 001E9130
    void pause(s32 fadeFrames); // 001E9240
    bool prepare(const sead::SafeString& label); // 001E8D48
    bool isPrepared(); // 00336C90
    void stop(s32 fadeFrames); // 00250B4C
    void setVolumeRate(s32 fadeFrames, f32 volumeRate); // 001E8CE8
    bool isPlaying(); // 0023F92C
    void update(); // 001E91DC
    void resume(s32 fadeFrames); // 001E9260
    bool setTempoRate(f32 rate); // 001E8F0C
    void startFromTick(s32 tick); // 0023F79C
    bool start(const sead::SafeString& label, s32 startSample); // 001E92D4
    void restartInTempo(); // 001E8F6C
    void setFxSend(f32 send); // 001E9318
    s32 getTick(); // 00336D1C
    bool isPaused(); // 00336DA8
    void updateBeat(); // 001E8E3C
    bool startCurrent(s32 startOffset, s32 startOffsetType); // 0023F7A4
    void unmuteTrack(s32 trackIndex, s32 fadeFrames); // 0023EF78
    void muteTrack(s32 trackIndex, s32 fadeFrames); // 00244C54
    void setInWater(bool isInWater); // 001E8DC4
    bool isEnded(); // 00336CDC
    void setLpfFreq(f32 lpfFreq); // 001E8D0C

    nw::snd::SoundHandle* mSoundHandle; // 4
    al::BgmBeatCounter* mBeatCounter; // 8
    al::BgmTrackCtrl* mTrackCtrl; // C
    bool mIsPrepared; // 10
    u8 unk11[0x3];
    s32 mTempoMode; // 14
    f32 mVolumeRate; // 18
    f32 mFxSend; // 1C
    f32 mLpfFreq; // 20
    bool mIsStopped; // 24
    u8 unk25[0x3];
    al::BgmPlayParam* mPlayParam; // 28
    bool mIsHurryUp; // 2C
    bool mIsInWater; // 2D
    bool mIsStartFromFirstBeat; // 2E
    u8 unk2F[0x1];
    al::BgmPlayParamList* mPlayParamList; // 30
};
