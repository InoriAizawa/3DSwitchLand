#pragma once

#include "Demo/DemoSceneObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerModelHolder;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// The player in a demo. The placement's arguments give an action for each cut, "<HideModel>" and "<ShowModel>" among them, and ModelName picks the set of animations.
// 0x94 bytes
class DemoPlayer : public DemoSceneObj
{
public:
    DemoPlayer(s32 figure, al::LiveActor* model, bool isUseModelHolder); // 0015ADEC
    virtual void setBaseMtx(sead::Matrix34f* mtx); // 0015AD34 v00
    virtual void end(); // 0015AD00 v04
    virtual void startCut(s32 cut); // 0015A86C v08
    virtual void init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo); // 0015A9D0 v0C
    virtual bool isCutEnd(); // 003288B0 v10
    al::LiveActor* getActor(); // 00328940
    void setFigure(s32 figure, s32 unused1, s32 unused2); // 0015A99C

    al::LiveActor* mModel; // 3C
    PlayerModelHolder* mModelHolder; // 40
    sead::Vector3f mTrans; // 44
    sead::Vector3f mRotate; // 50
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    u8 unk68[0xc];
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    s32 mFigure; // 80
    bool mIsGivenModel; // 84
    bool mIsUseModelHolder; // 85
    u8 unk86[0x2];
    s32* mCutEndFrames; // 88
    s32 mCutNum; // 8C
    s32 mCut; // 90
};
