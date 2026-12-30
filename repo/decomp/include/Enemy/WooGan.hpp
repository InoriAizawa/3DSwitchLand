#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WooGanNrvAppear;
class WooGanNrvDie;
class WooGanNrvDive;
class WooGanNrvMove;
class WooGanNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x80 bytes
class WooGan : public al::MapObjActor
{
public:
    WooGan(const sead::SafeString& a1); // 0030DC1C
    virtual void init(const al::ActorInitInfo& info); // 0030D968 v04
    virtual void appear(); // 0030DA2C v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030D8E0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030D858 v34

    f32 mMoveSpeed; // 60
    s32 mWaitTime; // 64
    bool mIsDiveAtRailGoal; // 68
    u8 unk69[0x3];
    s32 mRailSection; // 6C
    sead::Vector3f mClippingCenter; // 70
    s32 unk7C; // 7C
};

extern WooGanNrvAppear sWooGanNrvAppear;
extern WooGanNrvMove sWooGanNrvMove;
extern WooGanNrvWait sWooGanNrvWait;
extern WooGanNrvDive sWooGanNrvDive;
extern WooGanNrvDie sWooGanNrvDie;
