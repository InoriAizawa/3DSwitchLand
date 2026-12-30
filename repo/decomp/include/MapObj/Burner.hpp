#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BurnerNrvDelay;
class BurnerNrvEnd;
class BurnerNrvLoop;
class BurnerNrvStart;
class BurnerNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A burner that shoots a flame again and again while switch A is on. Without a wait time the flame stays.
// 0x84 bytes
class Burner : public al::MapObjActor
{
public:
    Burner(const sead::SafeString& name); // 00304360
    virtual void init(const al::ActorInitInfo& info); // 00304130 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00303F94 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00303EF4 v34
    void start(); // 0030432C
    void stop(); // 003040F0

    s32 mDelayStep; // 60
    s32 mWaitStep; // 64
    s32 mFireStep; // 68
    sead::Vector3f mFireScale; // 6C
    sead::Vector3f mClippingTrans; // 78
};

extern u8 data_003D5DEC[];
extern BurnerNrvDelay sBurnerNrvDelay;
extern BurnerNrvWait sBurnerNrvWait;
extern BurnerNrvStart sBurnerNrvStart;
extern BurnerNrvLoop sBurnerNrvLoop;
extern BurnerNrvEnd sBurnerNrvEnd;
extern sead::Vector3f sBurnerCoinOffset;
