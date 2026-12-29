#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NeedleRollerNrvFreeMove;
class NeedleRollerNrvMove;
class NeedleRollerNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class KeyPoseKeeper; }
namespace al { class MtxConnector; }

// 0xb0 bytes
class NeedleRoller : public al::MapObjActor
{
public:
    NeedleRoller(const sead::SafeString& name); // 0013D0F4
    virtual void init(const al::ActorInitInfo& info); // 0013CE54 v04
    virtual void initAfterPlacement(); // 0013CD9C v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0013CD60 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013C944 v34
    virtual void control(); // 0013D088 v4C

    al::MtxConnector* mMtxConnector; // 60
    al::KeyPoseKeeper* mKeyPoseKeeper; // 64
    sead::Quatf mInitQuat; // 68
    sead::Vector3f mInitTrans; // 78
    sead::Vector3f mMoveDir; // 84
    sead::Vector3f mSideDir; // 90
    f32 mMoveDistance; // 9C
    f32 mMinDistance; // A0
    f32 mMaxDistance; // A4
    f32 mSpeed; // A8
    f32 mRotateX; // AC
};

extern NeedleRollerNrvWait sNeedleRollerNrvWait;
extern NeedleRollerNrvMove sNeedleRollerNrvMove;
extern NeedleRollerNrvFreeMove sNeedleRollerNrvFreeMove;
