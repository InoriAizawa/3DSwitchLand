#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class SamboHead;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// One of the round parts of the cactus Sambo below its head. When the head is hit, all of them are blown down.
// 0x6c bytes
class SamboBody : public al::MapObjActor
{
public:
    SamboBody(const sead::SafeString& name); // 00321E84
    virtual void init(const al::ActorInitInfo& info); // 00321D14 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00321C10 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00321AF0 v34
    bool isBlowDownOrDead(); // 002173D8
    void startLand(); // 00321BE4
    void startWait(); // 00321C98
    bool isBlowDown(); // 00321E00
    void startMove(s32 index, s32 interval); // 00321E38
    void blowDownByHead(s32 index, u32 msg); // 00321CA4

    u32 mBlowDownMsg; // 60
    SamboHead* mHead; // 64
    EnemyStateBlowDown* mStateBlowDown; // 68
};
