#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockRouletteNrvEnd;
class BlockStateRoulette;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x68 bytes
class BlockRoulette : public al::MapObjActor
{
public:
    BlockRoulette(const sead::SafeString& name); // 0013EFEC
    virtual void init(const al::ActorInitInfo& info); // 0013EF54 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0013EE34 v34
    virtual void control(); // 0013EFD8 v4C

    BlockStateRoulette* mStateRoulette; // 60
    s32 mHitSeInterval; // 64
};

extern BlockRouletteNrvEnd sBlockRouletteNrvEnd;
