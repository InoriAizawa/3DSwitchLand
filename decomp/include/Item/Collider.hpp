#pragma once

#include "Boss/SphereHitInfo.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class CoinNrvGot;
struct S_0014102C_0;
struct S_0014102C_68;
struct S_0014102C_68_0;
struct S_0014102C_68_0_0;
namespace al { class Collider; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class SphereInterpolator; }
namespace al { class TriangleFilterBase; }

// 0x8 bytes, as far as is known
struct S_0014102C_68_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x70 bytes, as far as is known
struct S_0014102C_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
};

// What pushes an actor out of the stage. A depth below zero means that nothing of the kind was hit. mFlags: 1 moves along with the floor, 2 also asks how far a moving part pushed, 4 the offset turns with the actor, 8/10/20 a triangle's face (not only an edge) of a floor/wall/ceiling was hit.
// 0x200 bytes, as far as is known
class al::Collider
{
public:
    Collider(sead::Matrix34f* mtx, sead::Vector3f* trans, sead::Vector3f* gravity, f32 radius, f32 offsetY, s32 num); // 001EB65C
    bool findCollidePos(al::SphereInterpolator* interpolator, sead::Vector3f* position, f32* radius, al::SphereHitInfo* hitInfos, u32 maxHitInfoNum); // 001EA898
    void storeCurrentHitInfo(al::SphereHitInfo* hitInfos); // 001EAA3C
    void setCollisionPartsFilter(al::CollisionPartsFilterBase* filter); // 001EAF24
    F3 collide(const sead::Vector3f& velocity); // 001EAF2C
    void calcResultVec(al::SphereHitInfo* hitInfos, sead::Vector3f* fixVector, sead::Vector3f* fixNormal, bool isFirst, u32 startIndex); // 0023E920
    u32 obtainMoreCollisionHitInfo(al::SphereHitInfo* hitInfos, u32 maxHitInfoNum); // 0023EDA0
    void clear(); // 0024C9E4
    void calcCheckPos(sead::Vector3f* position); // 003370AC
    sead::Vector3f& getRecentOnGroundNormal(u32 interval); // 00337264

    al::TriangleFilterBase* mTriangleFilter; // 0
    al::CollisionPartsFilterBase* mPartsFilter; // 4
    sead::Matrix34f* mBaseMtx; // 8
    sead::Vector3f* mTransPtr; // C
    sead::Vector3f* mGravityPtr; // 10
    f32 mRadius; // 14
    f32 mOffsetY; // 18
    sead::Vector3f* mOffset; // 1C
    u32 mMaxHitInfoNum; // 20
    u32 mHitInfoNum; // 24
    al::SphereHitInfo* mHitInfos; // 28
    sead::Vector3f mFixVector; // 2C
    al::SphereHitInfo mFloorHitInfo; // 38
    f32 mFloorDepth; // C0
    al::SphereHitInfo mWallHitInfo; // C4
    f32 mWallDepth; // 14C
    al::SphereHitInfo mCeilingHitInfo; // 150
    f32 mCeilingDepth; // 1D8
    u32 mTimeInAir; // 1DC
    sead::Vector3f mLastFloorNormal; // 1E0
    u8 mFlags; // 1EC
    u8 unk1ED[0x3];
    sead::Vector3f mPreviousPosition; // 1F0
    f32 mPreviousRadius; // 1FC
};

// 0x4 bytes, as far as is known
struct S_0014102C_68
{
    S_0014102C_68_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0014102C_68_0
{
    S_0014102C_68_0_0* unk0; // 0
};

extern CoinNrvGot sCoinNrvGot;
