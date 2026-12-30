#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStatePressDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A ladybug that walks or flies in a row out of a generator, which moves it. Stepping on it gives count-up coins or a coin that pops out.
// 0x74 bytes
class Tenten : public al::MapObjActor
{
public:
    Tenten(const sead::SafeString& name); // 0030A374
    virtual void init(const al::ActorInitInfo& info); // 0030A068 v04
    virtual void kill(); // 0030A2A4 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00309F64 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00309E44 v34
    bool isWalkEnd(); // 0030A014
    void initOneUp(const al::ActorInitInfo& info); // 0030A04C
    void startTurn(); // 0030A350
    void startWalk(); // 0030A35C
    void setSpeed(const f32& speed); // 0030A368

    f32 mSpeed; // 60
    bool mIsFaceFront; // 64
    bool mIsOneUp; // 65
    u8 unk66[0x2];
    EnemyStateBlowDown* mStateBlowDown; // 68
    EnemyStatePressDown* mStateHipDropDown; // 6C
    bool mIsCountUpCoin; // 70
    u8 unk71[0x3];
};
