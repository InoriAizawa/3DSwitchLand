#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class PukupukuGeneratorNrvStandBy;
class PukupukuNrvBlowDown;
class PukupukuNrvMove;
class PukupukuNrvPressDown;
class PukupukuNrvStandBy;
class PukupukuNrvSwimReaction;
class PukupukuNrvTurn;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A Cheep Cheep, which swims to and fro on its rail.
// 0x68 bytes
class Pukupuku : public al::MapObjActor
{
public:
    Pukupuku(const sead::SafeString& name); // 003184EC
    virtual void init(const al::ActorInitInfo& info); // 003183B4 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00318324 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031823C v34

    f32 mMoveSpeed; // 60
    EnemyStateBlowDown* mStateBlowDown; // 64
};

extern PukupukuNrvStandBy sPukupukuNrvStandBy;
extern PukupukuNrvMove sPukupukuNrvMove;
extern PukupukuNrvTurn sPukupukuNrvTurn;
extern PukupukuNrvSwimReaction sPukupukuNrvSwimReaction;
extern PukupukuNrvPressDown sPukupukuNrvPressDown;
extern PukupukuNrvBlowDown sPukupukuNrvBlowDown;
extern PukupukuGeneratorNrvStandBy sPukupukuGeneratorNrvStandBy;
