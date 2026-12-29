#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PatanBoardStarterNrvOffWait;
class PatanBoardStarterNrvReaction;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x64 bytes
class PatanBoardStarter : public al::MapObjActor
{
public:
    PatanBoardStarter(const sead::SafeString& name); // 00181064
    virtual void init(const al::ActorInitInfo& info); // 00180F98 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00180F40 v34
    virtual void control(); // 00181050 v4C
    void offBySwitch(); // 00181014

    s32 mTimer; // 60
};

extern u8 data_003D5CEC[];
extern PatanBoardStarterNrvOffWait sPatanBoardStarterNrvOffWait;
extern PatanBoardStarterNrvReaction sPatanBoardStarterNrvReaction;
