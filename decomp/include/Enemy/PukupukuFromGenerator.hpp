#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStatePressDown;
class PukupukuFromGenerator;
class PukupukuFromGeneratorNrvBlowDown;
class PukupukuFromGeneratorNrvDisappear;
class PukupukuFromGeneratorNrvHipDropDown;
class PukupukuFromGeneratorNrvMove;
class PukupukuFromGeneratorNrvPressDown;
class PukupukuGenerator;
struct S_00184374_6C;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_00184374_6C
{
    u8 unk0[0x4];
};

// A Cheep Cheep of a generator, which swims to the end of its rail.
// 0x70 bytes
class PukupukuFromGenerator : public al::MapObjActor
{
public:
    PukupukuFromGenerator(const sead::SafeString& name); // 0019FF6C
    virtual void init(const al::ActorInitInfo& info); // 0019FE0C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0019FD24 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0019FC3C v34
    void start(bool isUseAppearAnim); // 0019FDB4

    f32 mMoveSpeed; // 60
    EnemyStateBlowDown* mStateBlowDown; // 64
    EnemyStatePressDown* mStatePressDown; // 68
    PukupukuGenerator* mGenerator; // 6C
};

extern PukupukuFromGeneratorNrvMove sPukupukuFromGeneratorNrvMove;
extern PukupukuFromGeneratorNrvDisappear sPukupukuFromGeneratorNrvDisappear;
extern PukupukuFromGeneratorNrvPressDown sPukupukuFromGeneratorNrvPressDown;
extern PukupukuFromGeneratorNrvHipDropDown sPukupukuFromGeneratorNrvHipDropDown;
extern PukupukuFromGeneratorNrvBlowDown sPukupukuFromGeneratorNrvBlowDown;
