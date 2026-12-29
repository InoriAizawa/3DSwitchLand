#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

namespace al { class BgmLine; }
namespace al { class BgmLineInfo; }
namespace al { class BgmLinePlayer; }
namespace al { class BgmPauseCtrl; }
namespace al { class BgmPlayParamList; }
namespace al { class BgmTrackState; }

// One of the places music comes from (stage, mini game, star, fanfare, note blocks); only the most important active one is heard.
// 0x28 bytes
class al::BgmLine : public al::NerveExecutor
{
public:
    BgmLine(al::BgmLineInfo* info, al::BgmPlayParamList* playParamList); // 00250258
    virtual void update(); // 001EA730 v0C
    void changeTracks(const al::BgmTrackState& state, s32 step); // 00248EC8
    void prepare(const char* kind); // 001EA4D4
    void stop(s32 fadeFrames, bool isWaitStop); // 00250304
    void pause(s32 fadeFrames); // 002490C4
    s32 getKeyNumber(); // 00336CC4
    void setTempoMode(s32 mode); // 001E8DD4
    s32 readTrackVariable(s32 trackNo, s32 varNo); // 001E9090
    bool writeVariable(s32 varNo, s32 value); // 001E8E88
    bool start(const char* kind); // 002503C4
    bool restart(); // 001EA574
    bool startAfterStop(const char* kind, s32 fadeFrames); // 001EA5C0
    bool startDelayed(const char* kind, s32 delay); // 001EA618
    void resume(s32 fadeFrames); // 00248E48
    bool isBeat(s32 beat); // 00336D60
    void setStartFromFirstBeat(bool isStartFromFirstBeat); // 00248EB4
    void changeVolume(s32 frames, f32 volume); // 00249128

    al::BgmLinePlayer* mPlayer; // 8
    al::BgmLineInfo* mInfo; // C
    bool mIsActive; // 10
    bool mIsPrevActive; // 11
    bool mIsJustEnded; // 12
    u8 unk13[0x1];
    s32 mStopFrames; // 14
    s32 mStartDelay; // 18
    const char* mNextKind; // 1C
    const char* mKind; // 20
    al::BgmPauseCtrl* mPauseCtrl; // 24
};
