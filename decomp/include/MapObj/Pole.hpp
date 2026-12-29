#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindEndParam;
class PlayerBindPuppet;
class PoleNrvBindStart;
class PoleNrvBindWait;
class PoleNrvFall;
class PoleNrvJump;
class PoleNrvTurnLeft;
class PoleNrvTurnRight;
class PoleNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// A pole that the player climbs. It has four faces, or two with 0 as the first argument, and is as long as its scale says.
// 0xc8 bytes
class Pole : public al::MapObjActor
{
public:
    Pole(const sead::SafeString& name); // 002D84D0
    virtual void init(const al::ActorInitInfo& info); // 002D7DB8 v04
    virtual void initAfterPlacement(); // 002D7CCC v08
    virtual void calcAnim(); // 002D8160 v20
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002D7930 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D6FE8 v34
    virtual void control(); // 002D8048 v4C
    void exeBindStart(); // 002D7984
    void exeFall(); // 002D7274
    void exeTurn(); // 002D7408
    void catchNearestFace(); // 002D7A78

    PlayerBindPuppet* mPuppet; // 60
    al::MtxConnector* mMtxConnector; // 64
    sead::Vector3f mClippingPos; // 68
    sead::Vector3f mInitialTrans; // 74
    sead::Quatf mInitialQuat; // 80
    sead::Vector3f mUpJointTrans; // 90
    sead::Vector3f mBindSensorPos; // 9C
    f32 mPuppetHeight; // A8
    f32 mFallSpeed; // AC
    s32 mFaceIndex; // B0
    al::CameraTicket* mCamera; // B4
    s32 mFaceNum; // B8
    u8 unkBC[0xc];
};

extern PoleNrvWait sPoleNrvWait;
extern PoleNrvBindStart sPoleNrvBindStart;
extern PoleNrvBindWait sPoleNrvBindWait;
extern PoleNrvFall sPoleNrvFall;
extern PoleNrvTurnLeft sPoleNrvTurnLeft;
extern PoleNrvTurnRight sPoleNrvTurnRight;
extern PoleNrvJump sPoleNrvJump;
extern PlayerBindEndParam sPoleBindEndParam;
