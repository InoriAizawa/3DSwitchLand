#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockStateItem;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x64 bytes
class BlockQuestion : public al::MapObjActor
{
public:
    BlockQuestion(const sead::SafeString& name); // 0013E914
    virtual void init(const al::ActorInitInfo& info); // 0013E840 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00268BD4 v34

    BlockStateItem* mStateBlockItem; // 60
};
