#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockDragon;
class BlockDragonHeadNrvDown;
class BlockDragonHeadNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x68 bytes
class BlockDragonHead : public al::MapObjActor
{
public:
    BlockDragonHead(const sead::SafeString& a1); // 00157434
    virtual void init(const al::ActorInitInfo& info); // 001571F4 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00157100 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00156F94 v34
    virtual void control(); // 00157298 v4C
    virtual void startDown(); // 001570C0 v60
    virtual bool isDown(); // 00157188 v64
    virtual bool isBroken() { return false; } // 0018BC34, v68
    virtual void startDamage(); // 001571BC v6C
    void exeDown(); // 001572B4

    BlockDragon* mBlockDragon; // 60
    s32 mFireBallHitInterval; // 64
};

extern BlockDragonHeadNrvWait sBlockDragonHeadNrvWait;
extern BlockDragonHeadNrvDown sBlockDragonHeadNrvDown;
