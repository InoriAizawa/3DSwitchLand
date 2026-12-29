#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/GrassItemType.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FlowerPot;
class Grass;
class GrassNrvWait;
class SnowCoverGrass;
class SnowCoverGrassNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x88 bytes
class Grass : public al::MapObjActor
{
public:
    Grass(const sead::SafeString& a1); // 002F7AA0
    virtual void init(const al::ActorInitInfo& info); // 002F7614 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F7290 v34
    void exeFireReaction(); // 002F74D4

    GrassItemType mItemType; // 60
    s32 mAppearedItemNum; // 64
    s32 mItemNum; // 68
    bool mIsTouched; // 6C
    bool mIsUsePot; // 6D
    u8 unk6E[0x2];
    FlowerPot* mFlowerPot; // 70
    SnowCoverGrass* mSnowCover; // 74
    sead::Quatf mInitQuat; // 78
};

namespace al { void registerSubActorSyncUpdate(al::LiveActor* actor, al::LiveActor* subActor); } // 001CB6BC
namespace al { bool isNear(al::LiveActor* actor, al::LiveActor* other, f32 distance); } // 0021E2C8

extern GrassNrvWait sGrassNrvWait;
extern SnowCoverGrassNrvWait sSnowCoverGrassNrvWait;
