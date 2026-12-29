#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003D5604_60;
class SwingLift;
class SwingLiftNrvStandBy;
class SwingLiftNrvSwing;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class SwingMovement; }

// 0x1c bytes, as far as is known
struct S_C_003D5604_60
{
    u8 unk0[0x18];
    f32 unk18; // 18
};

// A lift on a pendulum; its step turns against the swing, so that it stays level.
// 0x78 bytes
class SwingLift : public al::MapObjActor
{
public:
    SwingLift(const sead::SafeString& name); // 00323F6C
    virtual void init(const al::ActorInitInfo& info); // 00323C70 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00323C0C v34
    virtual void control(); // 00323DEC v4C
    void startByStageSwitch(); // 00323DB0
    void exeSwing(); // 00323E0C

    al::SwingMovement* mSwingMovement; // 60
    f32 mSwingAngle; // 64
    f32 mStepAngle; // 68
    bool mIsStartByTouch; // 6C
    u8 unk6D[0x3];
    f32 mPrevAngle; // 70
    bool mIs10M; // 74
    u8 unk75[0x3];
};

extern u8 data_003D5E7C[];
extern SwingLiftNrvStandBy sSwingLiftNrvStandBy;
extern SwingLiftNrvSwing sSwingLiftNrvSwing;
