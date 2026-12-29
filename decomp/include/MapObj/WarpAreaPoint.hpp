#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
class WarpAreaPoint;
class WarpAreaPointNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class AreaObjGroup; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// When the player enters one of its areas, the screen closes and the player falls from this point.
// 0x78 bytes
class WarpAreaPoint : public al::MapObjActor
{
public:
    WarpAreaPoint(const sead::SafeString& name); // 001457D8
    virtual void init(const al::ActorInitInfo& info); // 001456C4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00145528 v34

    PlayerBindPuppet* mPuppet; // 60
    al::AreaObjGroup* mAreaGroup; // 64
    sead::Vector3f mBindPos; // 68
    al::CameraTicket* mCameraTicket; // 74
};

namespace al { al::HitSensor* addHitSensorBindable(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius); } // 001DE2D4

extern WarpAreaPointNrvWait sWarpAreaPointNrvWait;
