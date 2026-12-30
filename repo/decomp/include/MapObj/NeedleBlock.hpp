#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NeedleBlockNrvMove;
class NeedleBlockNrvStop;
class NeedleBlockNrvWait;
class NeedleFloorNrvStop;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// A block with spikes that may move along a rail.
// 0x98 bytes
class NeedleBlock : public al::MapObjActor
{
public:
    NeedleBlock(const sead::SafeString& name); // 0012FAB0
    virtual void init(const al::ActorInitInfo& info); // 0012F934 v04
    virtual void initAfterPlacement(); // 0012F800 v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0012F7D0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012F700 v34

    f32 mRailSpeed; // 60
    s32 mStopStep; // 64
    sead::Vector3f mInitTrans; // 68
    sead::Quatf mInitQuat; // 74
    bool mIsConnect; // 84
    u8 unk85[0x3];
    al::MtxConnector* mMtxConnector; // 88
    sead::Vector3f mClippingCenter; // 8C
};

extern NeedleBlockNrvWait sNeedleBlockNrvWait;
extern NeedleBlockNrvMove sNeedleBlockNrvMove;
extern NeedleBlockNrvStop sNeedleBlockNrvStop;
extern NeedleFloorNrvStop sNeedleFloorNrvStop;
