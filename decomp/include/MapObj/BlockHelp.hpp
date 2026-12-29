#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockHelp;
class BlockStateItem;
struct S_C_003D469C_60;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x29 bytes, as far as is known
struct S_C_003D469C_60
{
    u8 unk0[0x28];
    u8 unk28; // 28
};

// The blocks that help after many misses: the white Tanooki leaf after five, the P-Wing after ten.
// 0x64 bytes
class BlockHelp : public al::MapObjActor
{
public:
    BlockHelp(const sead::SafeString& name); // 0031A618
    virtual void init(const al::ActorInitInfo& info); // 0031A4B8 v04
    virtual void makeActorAppeared(); // 0031A490 v10
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031A488 v34

    BlockStateItem* mStateBlockItem; // 60
};

namespace rp { bool isAppearBlockAssist(s32 checkpointIndex); } // 0016AF50
namespace rp { bool isAppearBlockHelp(s32 checkpointIndex); } // 0016B5E0
namespace rp { s32 getLastCourseIndex(); } // 0025B5A4
