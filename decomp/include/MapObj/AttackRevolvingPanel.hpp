#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AttackRevolvingPanelNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A panel that turns twice around its X axis when the player rolls, pounds or punches into it.
// 0x74 bytes
class AttackRevolvingPanel : public al::MapObjActor
{
public:
    AttackRevolvingPanel(const sead::SafeString& name); // 001928B8
    virtual void init(const al::ActorInitInfo& info); // 0019283C v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0019279C v34
    virtual void control(); // 001928AC v4C

    sead::Quatf mInitQuat; // 60
    f32 mRotateDegree; // 70
};

extern AttackRevolvingPanelNrvWait sAttackRevolvingPanelNrvWait;
