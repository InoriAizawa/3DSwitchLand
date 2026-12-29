#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BalanceTruck;
class BalanceTruckNrvFall;
class BalanceTruckNrvOnGround;
class BalanceTruckNrvRail;
class BlockRailRider;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }

// A cart on rails that runs toward the side the player stands on; mRideSide is 1 at the front, -1 at the back.
// 0xb4 bytes
class BalanceTruck : public al::MapObjActor
{
public:
    BalanceTruck(const sead::SafeString& name); // 00135418
    virtual void init(const al::ActorInitInfo& info); // 0013470C v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001341A8 v34
    virtual void control(); // 001348AC v4C
    void updateTilt(); // 0026D6B8
    void exeOnGround(); // 0013435C
    void exeFall(); // 00134E04

    BlockRailRider* mBlockRailRider; // 60
    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 64
    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 68
    sead::Quatf mInitQuat; // 6C
    sead::Vector3f mFallVelocity; // 7C
    f32 mTilt; // 88
    f32 mBoardAngle; // 8C
    s32 mRideSide; // 90
    s32 mRideSideBefore; // 94
    s32 mRideFrame; // 98
    f32 mSpeed; // 9C
    f32 mWheelAngleL; // A0
    f32 mWheelAngleR; // A4
    f32 mWheelSpeedL; // A8
    f32 mWheelSpeedR; // AC
    s32 mTiltFrame; // B0
};

namespace al { bool isRailReachedStart(al::LiveActor* actor); } // 003376D8

extern BalanceTruckNrvFall sBalanceTruckNrvFall;
extern BalanceTruckNrvOnGround sBalanceTruckNrvOnGround;
extern BalanceTruckNrvRail sBalanceTruckNrvRail;
