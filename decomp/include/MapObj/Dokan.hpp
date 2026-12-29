#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/DokanSwitchBType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Dokan;
class DokanGuide;
class DokanNrvDisappear;
class DokanNrvWait;
class PlayerBindPuppet;
struct S_C_003D226C_64;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }

// 0xc4 bytes, as far as is known
struct S_C_003D226C_64
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x50];
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    u8 unk80[0x10];
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    u8 unkA8[0xc];
    s32 unkB4; // B4
    u8 unkB8; // B8
    u8 unkB9; // B9
    u8 unkBA; // BA
    u8 unkBB; // BB
    s32 unkBC; // BC
    s32 unkC0; // C0
};

// A pipe that takes the player to the next one of its links; arg 6 is what it does with switch B, with arg 7 it shows the hint to press crouch.
// 0xc4 bytes
class Dokan : public al::MapObjActor
{
public:
    Dokan(const sead::SafeString& name); // 002F62F8
    virtual void init(const al::ActorInitInfo& info); // 002F5930 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F5668 v34
    virtual void control(); // 002F5EE8 v4C
    void exeReady(); // 002F5F14
    void exeMoveToExit(); // 002F6154

    PlayerBindPuppet* mPuppet; // 60
    Dokan* mExitDokan; // 64
    al::CameraTicket* mExitCamera; // 68
    DokanGuide* mDokanGuide; // 6C
    sead::Quatf mStartQuat; // 70
    sead::Quatf mEndQuat; // 80
    sead::Vector3f mStartTrans; // 90
    sead::Vector3f mEndTrans; // 9C
    sead::Vector3f mDokanTrans; // A8
    s32 mTouchTimer; // B4
    bool mIsSide; // B8
    bool mIsOutOnly; // B9
    bool mIsPlayerComingOut; // BA
    bool mIsInWater; // BB
    s32 mGuideTimer; // BC
    DokanSwitchBType mSwitchBType; // C0
};

extern DokanNrvWait sDokanNrvWait;
extern DokanNrvDisappear sDokanNrvDisappear;
