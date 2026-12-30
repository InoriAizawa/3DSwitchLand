#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockDragon;
class BlockDragonBody;
class BlockDragonBodyNrvAfter;
class BlockDragonBodyNrvDown;
struct S_C_003C9A2C_64;
struct S_C_003C9A2C_64_0;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003C9A2C_64
{
    S_C_003C9A2C_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C9A2C_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// One of the pieces between a block dragon's head and its tail; it breaks when it is hit from below or by a tail.
// 0x6c bytes
class BlockDragonBody : public al::MapObjActor
{
public:
    BlockDragonBody(const sead::SafeString& a1); // 00156F58
    virtual void init(const al::ActorInitInfo& info); // 00156CB0 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00156BD4 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001569B8 v34
    virtual void startDown(); // 00156BB4 v60
    virtual bool isDown(); // 00156C70 v64
    virtual bool isBroken(); // 00156CA4 v68
    void exeDown(); // 00156DF4

    BlockDragon* mBlockDragon; // 60
    al::BreakModel* mBreakModel; // 64
    s32 mFireBallHitInterval; // 68
};

extern BlockDragonBodyNrvAfter sBlockDragonBodyNrvAfter;
extern BlockDragonBodyNrvDown sBlockDragonBodyNrvDown;
