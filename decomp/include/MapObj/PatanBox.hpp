#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PatanBoxNrvOpen;
class PatanBoxNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A box whose lid opens when the player stands on it, and closes again when its switch goes off.
// 0x64 bytes
class PatanBox : public al::MapObjActor
{
public:
    PatanBox(const sead::SafeString& name); // 0031674C
    virtual void init(const al::ActorInitInfo& info); // 00316698 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00316640 v34
    virtual void control(); // 00316738 v4C
    void closeBySwitch(); // 003166FC

    s32 mTimer; // 60
};

extern u8 data_003D5E2C[];
extern PatanBoxNrvWait sPatanBoxNrvWait;
extern PatanBoxNrvOpen sPatanBoxNrvOpen;
