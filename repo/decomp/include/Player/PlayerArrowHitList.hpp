#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerArrowHitList;
struct S_001767B0_14;
struct S_001767C0;
namespace al { class ArrowHitInfo; }
namespace al { class CollisionParts; }
namespace al { class Triangle; }

// 0x6c bytes, as far as is known
struct S_001767C0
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
    u8 unk5C[0x4];
    sead::Vector3f unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_001767B0_14
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
class PlayerArrowHitList
{
public:
    PlayerArrowHitList(s32 capacity); // 00176944
    void clear(); // 001767B0
    bool add(const sead::Vector3f& pos, const sead::Vector3f& normal, al::CollisionParts* collisionParts, al::Triangle* triangle); // 001767C0
    al::Triangle* getTriangle(s32 index); // 00216EBC

    u32 mCapacity; // 0
    u32 mNum; // 4
    sead::Vector3f* mPositions; // 8
    sead::Vector3f* mNormals; // C
    al::CollisionParts* mLastCollisionParts; // 10
    al::CollisionParts** mCollisionParts; // 14
    al::Triangle* mTriangles; // 18
};

namespace al { al::ArrowHitInfo* getStrikeArrowInfo(u32 index); } // 0025C9C4
