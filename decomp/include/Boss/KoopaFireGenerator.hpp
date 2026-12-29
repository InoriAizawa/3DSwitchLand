#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KoopaFireGeneratorNrvInterval;
class KoopaFireGeneratorNrvShoot;
class KoopaFireGeneratorNrvStartDelay;
class KoopaFires;
namespace al { class ActorInitInfo; }

// Shoots Bowser's fire along its front, over and over or as many times as it is told.
// 0x74 bytes
class KoopaFireGenerator : public al::MapObjActor
{
public:
    KoopaFireGenerator(const sead::SafeString& name); // 00189478
    virtual void init(const al::ActorInitInfo& info); // 00189384 v04

    KoopaFires* mFires; // 60
    s32 mLifeTime; // 64
    s32 mStartDelay; // 68
    s32 mShootNum; // 6C
    bool mIsFirstShot; // 70
    u8 unk71[0x3];
};

extern KoopaFireGeneratorNrvStartDelay sKoopaFireGeneratorNrvStartDelay;
extern KoopaFireGeneratorNrvInterval sKoopaFireGeneratorNrvInterval;
extern KoopaFireGeneratorNrvShoot sKoopaFireGeneratorNrvShoot;
