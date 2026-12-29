#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockStateItem;
class BlockTransparentNrvBlockItem;
class BlockTransparentNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// An invisible block; it is there only once the player jumps against it from below.
// 0x64 bytes
class BlockTransparent : public al::MapObjActor
{
public:
    BlockTransparent(const sead::SafeString& name); // 00168A30
    virtual void init(const al::ActorInitInfo& info); // 0016894C v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001688D4 v34

    BlockStateItem* mStateBlockItem; // 60
};

extern BlockTransparentNrvWait sBlockTransparentNrvWait;
extern BlockTransparentNrvBlockItem sBlockTransparentNrvBlockItem;
