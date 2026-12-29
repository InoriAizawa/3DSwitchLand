#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NeedleFloorNrvAttack;
class NeedleFloorNrvDelay;
class NeedleFloorNrvEnd;
class NeedleFloorNrvSign;
class NeedleFloorNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// A floor whose spikes come out again and again; stage switches start and stop it.
// 0x70 bytes
class NeedleFloor : public al::MapObjActor
{
public:
    NeedleFloor(const sead::SafeString& name); // 0012FE60
    virtual void init(const al::ActorInitInfo& info); // 0012FB74 v04
    virtual void makeActorAppeared(); // 0012FB54 v10
    virtual void makeActorDead(); // 0012FB34 v18
    void startByStageSwitch(); // 0012FE2C
    void stopByStageSwitch(); // 0012FE20

    al::LiveActor* mNeedleCollision; // 60
    s32 mStartDelay; // 64
    s32 mWaitStep; // 68
    s32 mAttackStep; // 6C
};

extern u8 data_003D5B1C[];
extern NeedleFloorNrvDelay sNeedleFloorNrvDelay;
extern NeedleFloorNrvWait sNeedleFloorNrvWait;
extern NeedleFloorNrvSign sNeedleFloorNrvSign;
extern NeedleFloorNrvAttack sNeedleFloorNrvAttack;
extern NeedleFloorNrvEnd sNeedleFloorNrvEnd;
