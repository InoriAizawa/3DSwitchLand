#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace al { class BgmChangeAreaChecker; }
namespace al { class BgmLine; }
namespace al { class BgmLineDirector; }
namespace al { class BgmLineFanfare; }
namespace al { class BgmLineNoteObj; }
namespace al { class BgmPlayParamList; }
namespace al { class BgmTrackState; }
namespace al { class StageBgmInfo; }

// Music plays on lines (the stage, minigames, the star, fanfares, note objects) that a stage can set by itself in SoundData/BgmTable; the rest comes from the entry "Default".
// 0x3c bytes
class al::BgmLineDirector : public al::NerveExecutor, public sead::IDisposer
{
public:
    BgmLineDirector(); // 001D3E28
    ~BgmLineDirector(); // 001D3EA0
    void endJingle(const char* bgmName); // 001D36D4
    void init(const char* stageName, s32 scenario, al::BgmPlayParamList* playParamList); // 001D3AFC
    void updateChangeArea(); // 001D32C8
    void stopAll(s32 fadeFrames); // 001D34D8
    void changeStageBgmTracks(const al::BgmTrackState& state, s32 step); // 00248EC0
    void startMiniGameTrack(s32 step); // 00248E40
    void setInWater(bool isInWater); // 001EA608
    void stopStarLine(s32 fadeFrames); // 001D356C
    void prepareStageLine(const char* kind); // 001EA4CC
    void startPreparedStageLine(); // 001EA65C
    bool isPreparedStageLine(); // 00337054
    void pauseAll(); // 001D3A4C
    al::BgmLine* findPlayingLine(); // 00248E58
    void stopMiniGameLine(s32 fadeFrames); // 001D3774
    void changeVolume(s32 frames, f32 volume); // 002490D4
    void pause(s32 fadeFrames); // 001D3DC8
    void resume(s32 fadeFrames); // 001D3DF8
    void startNoteObjLine(const char* name); // 001D3938
    void playNoteObjLineNote(s32 noteIndex, f32 tempoRate); // 001D367C
    void stopNoteObjLine(s32 fadeFrames); // 001D3590
    void changeToNoteObjLine(); // 001D38F8
    void startHurryUp(); // 001D35B4
    void endHurryUp(); // 001D3798
    void setTempoMode(s32 mode); // 001D3838
    void setStageLineFxSend(f32 send); // 001EA798
    void updateBeat(); // 001EA66C
    bool startStageLine(const char* kind); // 00248FD0
    void startFanfareLine(const char* kind); // 001D389C
    void startMiniGameLine(const char* kind, s32 delay); // 001D3978
    void startStageLineAuto(const char* kind); // 001D3A88
    void startStarLine(const char* kind); // 0025034C
    void updateLines(); // 001D3CB8
    void pauseStageLine(s32 fadeFrames); // 002490BC
    void setStageLineLpfFreq(f32 lpfFreq); // 001EA5B0

    al::BgmLine* mStageLine; // 18
    al::BgmLine* mMiniGameLine; // 1C
    al::BgmLine* mStarLine; // 20
    al::BgmLineFanfare* mFanfareLine; // 24
    al::BgmLineNoteObj* mNoteObjLine; // 28
    al::StageBgmInfo* mStageBgmInfo; // 2C
    al::BgmPlayParamList* mPlayParamList; // 30
    al::BgmChangeAreaChecker* mChangeAreaChecker; // 34
    bool mIsUpdateChangeArea; // 38
    bool mIsKeepHurryUp; // 39
    u8 unk3A[0x2];
};
