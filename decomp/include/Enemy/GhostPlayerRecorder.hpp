#pragma once

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

class GhostPlayer;
class GhostPlayerFrame;

// 0x20 bytes
class GhostPlayerRecorder : public al::ISceneObj
{
public:
    GhostPlayerRecorder(); // 0018D820
    virtual void initSceneObj(); // 0018D3FC v08
    void create(s32 frameNum); // 0018D398
    void apply(GhostPlayer* ghostPlayer, bool isApplyAnim, bool isApplyPose, s32 delay); // 0018D458
    bool isRecorded(s32 delay); // 0018D604
    void stopGhostPlayer(s32 delay, bool isGoal); // 0012C678
    void restartGhostPlayer(s32 delay); // 0012C6A0
    void record(); // 0018D638
    void stopRecord(); // 0018D5EC
    void restartRecord(); // 0018D5F8

    GhostPlayerFrame* mFrames; // 4
    GhostPlayer* mGhostPlayer; // 8
    s32 mFrameNum; // C
    s32 mWriteIndex; // 10
    s32 unk14; // 14
    s32 mIsStopRecord; // 18
    bool mIsFirstLap; // 1C
    bool mIsLastHidden; // 1D
    u8 unk1E[0x2];
};
