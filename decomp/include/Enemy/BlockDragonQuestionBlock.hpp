#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockDragon;
class BlockDragonQuestionBlock;
class BlockDragonQuestionBlockNrvAfter;
class BlockDragonQuestionBlockNrvDown;
struct S_C_003D0ABC_64;
struct S_C_003D0ABC_64_0;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }

// 0x10 bytes, as far as is known
struct S_C_003D0ABC_64_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003D0ABC_64
{
    S_C_003D0ABC_64_0* unk0; // 0
};

// A question block in a block dragon's body: it lets its item out when it is hit.
// 0x74 bytes
class BlockDragonQuestionBlock : public al::MapObjActor
{
public:
    BlockDragonQuestionBlock(const sead::SafeString& name, s32 itemType); // 001A8EAC
    virtual void init(const al::ActorInitInfo& info); // 001A8B60 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001A8A84 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001A87C0 v34
    virtual void startDown(); // 001A8A64 v60
    virtual bool isDown(); // 001A8B20 v64
    virtual bool isBroken(); // 001A8B54 v68

    BlockDragon* mBlockDragon; // 60
    al::BreakModel* mBreakModel; // 64
    ItemType mItemType; // 68
    const char* mItemAppearSeName; // 6C
    s32 mFireBallHitInterval; // 70
};

extern BlockDragonQuestionBlockNrvAfter sBlockDragonQuestionBlockNrvAfter;
extern BlockDragonQuestionBlockNrvDown sBlockDragonQuestionBlockNrvDown;
