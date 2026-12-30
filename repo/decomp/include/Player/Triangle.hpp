#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class PlayerSphereHitList;
struct S_00184AB0_1C;
struct S_00184ABC;
struct S_0018F450_0;
struct S_001D43D4_10;
struct S_001D43D4_10_8;
struct S_001D43D4_14;
struct S_001D43D4_14_8;
namespace al { class CollisionParts; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class KCPrismData; }
namespace al { class SphereHitInfo; }
namespace al { class Triangle; }
namespace al { class TriangleFilterBase; }

// 0x84 bytes, as far as is known
struct S_00184ABC
{
    s32 unk0; // 0
    s32 unk4; // 4
    sead::Vector3f unk8; // 8
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    f32 unk5C; // 5C
    sead::Vector3f unk60; // 60
    u8 unk6C[0xc];
    sead::Vector3f unk78; // 78
};

// 0xc bytes, as far as is known
struct S_001D43D4_14
{
    u8 unk0[0x8];
    S_001D43D4_14_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D43D4_14_8
{
    s32 unk0; // 0
};

// 0x124 bytes, as far as is known
struct S_0018F450_0
{
    u8 unk0[0x11c];
    s32 unk11C; // 11C
    s32 unk120; // 120
};

// 0xc bytes, as far as is known
struct S_001D43D4_10
{
    u8 unk0[0x8];
    S_001D43D4_10_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D43D4_10_8
{
    s32 unk0; // 0
};

// 0x5c bytes, as far as is known
class al::Triangle
{
public:
    Triangle(); // 0026F620
    void calcForceMovePower(sead::Vector3f* power, const sead::Vector3f& position); // 00331F10
    bool isHostMoved(); // 00337454
    sead::Vector3f& getNormal(s32 index); // 00262DCC
    void fillData(al::CollisionParts* parts, al::KCPrismData* prism); // 00216C58
    sead::Vector3f& getFaceNormal(); // 00242E14
    sead::Vector3f& getEdgeNormal(s32 index); // 0025C758
    sead::Vector3f& getVertex(s32 index); // 0025C768
    void copy(const al::Triangle& other); // 0025C8DC

    al::CollisionParts* mCollisionParts; // 0
    void* mPrism; // 4
    sead::Vector3f mNormals[4]; // 8
    sead::Vector3f mVertices[3]; // 38
};

// 0x4 bytes, as far as is known
struct S_00184AB0_1C
{
    s32 unk0; // 0
};

// 0x24 bytes, as far as is known
class PlayerSphereHitList
{
public:
    PlayerSphereHitList(s32 capacity); // 00184C7C
    void clear(); // 00184AB0
    bool add(const sead::Vector3f& pos, const sead::Vector3f& normal, const sead::Vector3f& movingReaction, f32 depth, al::CollisionParts* collisionParts, al::Triangle* triangle); // 00184ABC
    al::Triangle* getTriangle(s32 index); // 00216EA8

    u32 mCapacity; // 0
    u32 mNum; // 4
    sead::Vector3f* mPositions; // 8
    sead::Vector3f* mNormals; // C
    f32* mDepths; // 10
    sead::Vector3f* mMovingReactions; // 14
    al::CollisionParts* mLastCollisionParts; // 18
    al::CollisionParts** mCollisionParts; // 1C
    al::Triangle* mTriangles; // 20
};

namespace rp { s32 getPlayerFloorCode(const al::Triangle& triangle); } // 0018F450
namespace al { al::SphereHitInfo* getStrikeSphereInfo(u32 index); } // 001D43B8
namespace al { s32 checkStrikeSphere(const sead::Vector3f& center, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius); } // 001D43E4
