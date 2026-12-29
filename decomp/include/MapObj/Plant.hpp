#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class Plant;
class PlantNrvBlowDown;
class PlantNrvBreak;
class PlantNrvTrampled;
class PlantNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// A plant that breaks or flies off when it is hit and then gives its item; Arg0 is its color, Arg1 puts it in a pot, Arg2 leaves a trace on the ground.
// 0x80 bytes
class Plant : public al::MapObjActor
{
public:
    Plant(const sead::SafeString& name); // 002F92BC
    virtual void init(const al::ActorInitInfo& info); // 002F9058 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F8FF8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F8D64 v34

    sead::Quatf mInitQuat; // 60
    al::LiveActor* mTraceModel; // 70
    EnemyStateBlowDown* mStateBlowDown; // 74
    ItemType mItemType; // 78
    u32 mAttackMsg; // 7C
};

namespace al { bool isMsg51(u32 msg); } // 001E13B8
namespace rp { void appearItemPopUpAboveByMsg(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat, u32 msg); } // 002D1064
namespace rp { ItemType initItemAndCountUpCoinByObjectName(al::LiveActor* actor, const al::ActorInitInfo& info, const char* prefix); } // 002D11DC
namespace al { f32 getMclAnimFrameMax(al::LiveActor* actor); } // 00332C6C

extern PlantNrvWait sPlantNrvWait;
extern PlantNrvTrampled sPlantNrvTrampled;
extern PlantNrvBlowDown sPlantNrvBlowDown;
extern PlantNrvBreak sPlantNrvBreak;
