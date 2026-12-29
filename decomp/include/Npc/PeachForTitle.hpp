#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PeachForTitleNrvTrampled;
class PeachForTitleNrvTurn;
class PeachForTitleNrvWaitA;
class PeachForTitleNrvWaitB;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// Peach on the title screen: turns to the player, and minds being jumped on.
// 0x64 bytes
class PeachForTitle : public al::MapObjActor
{
public:
    PeachForTitle(const sead::SafeString& name); // 00143740
    virtual void init(const al::ActorInitInfo& info); // 0014370C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0014369C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001435E4 v34

    s32 mTurnStep; // 60
};

extern PeachForTitleNrvWaitA sPeachForTitleNrvWaitA;
extern PeachForTitleNrvWaitB sPeachForTitleNrvWaitB;
extern PeachForTitleNrvTurn sPeachForTitleNrvTurn;
extern PeachForTitleNrvTrampled sPeachForTitleNrvTrampled;
