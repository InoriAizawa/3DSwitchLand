#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockBrickItemNrvBlockItem;
class BlockStateItem;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A brick that has an item in it.
// 0x64 bytes
class BlockBrickItem : public al::MapObjActor
{
public:
    BlockBrickItem(const sead::SafeString& name); // 00146B34
    virtual void init(const al::ActorInitInfo& info); // 00146A64 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00146A5C v34

    BlockStateItem* mStateBlockItem; // 60
};

extern BlockBrickItemNrvBlockItem sBlockBrickItemNrvBlockItem;
