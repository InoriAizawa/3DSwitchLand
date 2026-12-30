#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NeedleTrapNrvAttackSign;
class NeedleTrapNrvDelay;
class NeedleTrapNrvSwitchWait;
namespace al { class ActorInitInfo; }
namespace al { class CollisionObj; }

// 0x70 bytes
class NeedleTrap : public al::MapObjActor
{
public:
    NeedleTrap(const sead::SafeString& name); // 0011EC3C
    virtual void init(const al::ActorInitInfo& info); // 0011EAB0 v04
    virtual void makeActorAppeared(); // 0011EA90 v10
    virtual void makeActorDead(); // 0011EA70 v18
    void startBySwitch(); // 0011EC08

    al::CollisionObj* mNeedleCollision; // 60
    s32 mDelayStep; // 64
    s32 mWaitStep; // 68
    s32 mAttackStep; // 6C
};

extern NeedleTrapNrvSwitchWait sNeedleTrapNrvSwitchWait;
extern NeedleTrapNrvDelay sNeedleTrapNrvDelay;
extern NeedleTrapNrvAttackSign sNeedleTrapNrvAttackSign;
