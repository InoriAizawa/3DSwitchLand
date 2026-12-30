#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FlowerPot;
class GrassMike;
class GrassMikeNrvReaction;
struct S_C_003D4C0C_64;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_C_003D4C0C_64
{
    u8 unk0[0x4];
};

// Grass that is blown away by the player, an attack or a breath into the microphone, and may leave an item.
// 0x84 bytes
class GrassMike : public al::MapObjActor
{
public:
    GrassMike(const sead::SafeString& name); // 0031C280
    virtual void init(const al::ActorInitInfo& info); // 0031BDA8 v04
    virtual void movement(); // 0031C134 v1C
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031BA7C v34
    void exeReaction(); // 0031BC1C
    void appearItem(); // 0031B870

    s32 mIsCoin; // 60
    s32 mMicFrames; // 64
    s32 mColor; // 68
    s32 mItemIndex; // 6C
    s32 mItemDirIndex; // 70
    sead::Vector3f mFrontDir; // 74
    FlowerPot* mFlowerPot; // 80
};

namespace al { sead::Vector3f* getSceneCameraAt(); } // 001CD5F0

extern GrassMikeNrvReaction sGrassMikeNrvReaction;
