#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerArrowHitList;
namespace al { class CollisionParts; }

// 0x8 bytes
class PlayerArrowChecker
{
public:
    PlayerArrowChecker(); // 001B7F38
    virtual bool check(const sead::Vector3f& start, const sead::Vector3f& arrow); // 001B7EB4 v00
    virtual s32 getHitNum(); // 0032EAB4 v04
    virtual sead::Vector3f& getHitPos(s32 index); // 0032EAC0 v08
    virtual sead::Vector3f& getHitNormal(s32 index); // 0032EAD4 v0C
    virtual al::CollisionParts* getHitCollisionParts(s32 index); // 0032EAA4 v10
    virtual s32 getHitFloorCode(s32 index); // 0018F43C v14
    virtual s32 getHitWallCode(s32 index); // 0032EA7C v18
    virtual s32 getHitSoundCode(s32 index); // 0032EA90 v1C

    PlayerArrowHitList* mHitList; // 4
};
