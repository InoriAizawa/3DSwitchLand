#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NutLiftNrvMove;
class NutLiftNrvSwitchWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A nut on a screw: running on it turns it, and turning moves it along the screw.
// 0xb4 bytes
class NutLift : public al::MapObjActor
{
public:
    NutLift(const sead::SafeString& name); // 00312DE8
    virtual void init(const al::ActorInitInfo& info); // 00312998 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003128FC v34
    virtual void control(); // 00312B24 v4C
    void exeMove(); // 00312C5C
    void startMoveBySwitch(); // 00312AF0

    sead::Quatf mInitQuat; // 60
    sead::Vector3f mInitTrans; // 70
    sead::Vector3f mUpDir; // 7C
    sead::Vector3f mPrevTouchPos; // 88
    sead::Vector3f mTouchPos; // 94
    bool mIsPlayerOn; // A0
    bool mIsPlayerOnPrev; // A1
    u8 unkA2[0x2];
    f32 mRotateDegree; // A4
    f32 mRotateSpeed; // A8
    f32 mMoveDistance; // AC
    f32 mMaxRotateDegree; // B0
};

extern u8 data_003D5E0C[];
extern NutLiftNrvSwitchWait sNutLiftNrvSwitchWait;
extern NutLiftNrvMove sNutLiftNrvMove;
