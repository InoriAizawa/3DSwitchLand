#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStatePressDown;
class PataKuribo;
class PataKuriboNrvBlowDown;
class PataKuriboNrvHipDropDown;
class PataKuriboNrvMove;
class PataKuriboNrvPressDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class KeyPoseKeeper; }

// 0x70 bytes
class PataKuribo : public al::MapObjActor
{
public:
    PataKuribo(const sead::SafeString& name); // 001202E8
    virtual void init(const al::ActorInitInfo& info); // 001201D0 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00120138 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011FF6C v34

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    EnemyStateBlowDown* mBlowDownState; // 64
    EnemyStatePressDown* mHipDropDownState; // 68
    s32 mMoveStep; // 6C
};

namespace al { s32 calcKeyMoveTime(al::KeyPoseKeeper* keeper, f32 speed); } // 001E0F38

extern PataKuriboNrvMove sPataKuriboNrvMove;
extern PataKuriboNrvPressDown sPataKuriboNrvPressDown;
extern PataKuriboNrvHipDropDown sPataKuriboNrvHipDropDown;
extern PataKuriboNrvBlowDown sPataKuriboNrvBlowDown;
