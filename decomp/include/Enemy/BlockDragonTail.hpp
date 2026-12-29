#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockDragon;
class BlockDragonTailNrvDamage;
class BlockDragonTailNrvDown;
class BlockDragonTailNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x68 bytes
class BlockDragonTail : public al::MapObjActor
{
public:
    BlockDragonTail(const sead::SafeString& a1); // 0015790C
    virtual void init(const al::ActorInitInfo& info); // 001576CC v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001575D8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0015746C v34
    virtual void control(); // 00157770 v4C
    virtual void startDown(); // 00157598 v60
    virtual bool isDown(); // 00157660 v64
    virtual bool isBroken() { return false; } // 0018BC34, v68
    void exeDown(); // 0015778C
    void startDamage(); // 00157694

    BlockDragon* mBlockDragon; // 60
    s32 mFireBallHitInterval; // 64
};

extern BlockDragonTailNrvWait sBlockDragonTailNrvWait;
extern BlockDragonTailNrvDamage sBlockDragonTailNrvDamage;
extern BlockDragonTailNrvDown sBlockDragonTailNrvDown;
