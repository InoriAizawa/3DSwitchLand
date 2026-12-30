#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerSphereHitList;
namespace al { class CollisionParts; }

// 0x8 bytes
class PlayerSphereChecker
{
public:
    PlayerSphereChecker(); // 001B9114
    virtual bool check(const sead::Vector3f& center, f32 radius); // 001B9078 v00
    virtual s32 getHitNum(); // 0032ED18 v04
    virtual sead::Vector3f& getHitPos(s32 index); // 0032ED24 v08
    virtual sead::Vector3f& getHitNormal(s32 index); // 0032ED4C v0C
    virtual f32 getHitDepth(s32 index); // 0032ED38 v10
    virtual sead::Vector3f& getHitMovingReaction(s32 index); // 0032EC94 v14
    virtual al::CollisionParts* getHitCollisionParts(s32 index); // 0032EC84 v18
    virtual s32 getHitFloorCode(s32 index); // 0032EC48 v1C
    virtual s32 getHitWallCode(s32 index); // 0032EC5C v20
    virtual s32 getHitSoundCode(s32 index); // 0032EC70 v24

    PlayerSphereHitList* mHitList; // 4
};
