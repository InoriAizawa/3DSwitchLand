#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class CollisionObj; }
namespace al { class HitSensor; }
namespace al { class LiveActorGroup; }

// The switch behind Bowser: it breaks the bridge or the pillars linked to it.
// 0x74 bytes
class KoopaSwitch : public al::MapObjActor
{
public:
    KoopaSwitch(const sead::SafeString& name); // 0025A930
    virtual void init(const al::ActorInitInfo& info); // 0012E6B0 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012E4B4 v34
    virtual void control(); // 0012E928 v4C
    void exePress(); // 0012E284
    void exeTurn(); // 0012E934
    void forcePress(); // 0012E3E4
    void breakPillars(); // 0012E64C
    void endPress(); // 0026F96C
    bool isPressed(); // 0032682C
    void onStageSwitch(); // 0026F9DC

    al::CollisionObj* mOffCollision; // 60
    PlayerBindPuppet* mPuppet; // 64
    bool mIsLast; // 68
    u8 unk69[0x3];
    al::LiveActorGroup* mBreakPillarGroup; // 6C
    f32 mTurnSpeed; // 70
};
