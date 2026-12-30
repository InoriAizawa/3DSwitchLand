#pragma once

#include "Library/Collision/CollisionLocation.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class JMapInfo;
class JMapInfoIter;
struct S_00333A0C;
struct S_00333A0C_0;
struct S_00333A24;
struct S_00333A24_0;
struct S_00333A3C;
struct S_00333A3C_0;
struct S_00333A54;
struct S_00333A54_0;
struct S_00333A6C;
struct S_00333A6C_;
struct S_00333A6C__;
struct S_00333A6C___;
struct S_00333A6C____;
struct S_00333A6C_____0;
namespace al { class KCHitInfoBuffer; }
namespace al { class KCPrismData; }
namespace al { class KCPrismHeader; }
namespace al { class KCollisionServer; }
namespace sead { class Vector3u; }

// 0xc bytes, as far as is known
struct S_00333A6C___
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00333A6C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00333A6C__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00333A6C_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// A triangle of a kcl file: a corner, its normal and those of its edges, as indexes.
// 0x10 bytes, as far as is known
class al::KCPrismData
{
public:
    f32 mHeight; // 0
    u16 mPositionIndex; // 4
    u16 mFaceNormalIndex; // 6
    u16 mEdgeNormal1Index; // 8
    u16 mEdgeNormal2Index; // A
    u16 mEdgeNormal3Index; // C
    u16 mAttributeIndex; // E
};

// 0x4 bytes, as far as is known
struct S_00333A0C
{
    S_00333A0C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00333A0C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00333A24
{
    S_00333A24_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00333A24_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00333A3C
{
    S_00333A3C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00333A3C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00333A54
{
    S_00333A54_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00333A54_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00333A6C____
{
    S_00333A6C_____0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_00333A6C_____0
{
    u8 unk0[0x14];
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0xc bytes, as far as is known
class al::KCollisionServer
{
public:
    KCollisionServer(); // 001D09C8
    void initKCollisionServer(void* a1, void* a2); // 001D0968
    u32 checkSphere(const sead::Vector3f& position, u32 maxHitNum, al::KCHitInfoBuffer* hitInfos, f32 radius); // 001CFCA8
    u32 checkSphereForPlayer(const sead::Vector3f& position, u32 maxHitNum, al::KCHitInfoBuffer* hitInfos, f32 radius); // 001D045C
    al::KCPrismData* checkArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, al::KCHitInfoBuffer* hitInfos, u32* hitNum, u32 maxHitNum); // 00333148
    bool hitArrow(al::KCPrismData* prism, const sead::Vector3f& start, const sead::Vector3f& arrow, f32* rate, CollisionLocation* location); // 00332EF0
    bool hitSphere(al::KCPrismData* prism, const sead::Vector3f& position, f32* depth, f32 radius, CollisionLocation* location); // 001CF7E8
    bool hitSphereForPlayer(al::KCPrismData* prism, const sead::Vector3f& position, f32* depth, f32 radius, CollisionLocation* location); // 001CFF9C
    bool calcBlockArea(sead::Vector3u* min, sead::Vector3u* max, const sead::Vector3f& minPosition, const sead::Vector3f& maxPosition); // 00333A6C
    u16* searchBlock(s32* blockShift, const sead::Vector3u& position); // 0024A0D8
    void getPosition(sead::Vector3f* position, al::KCPrismData* prism, s32 index); // 00249F14
    sead::Vector3f& getNormal(u32 index); // 00216D80
    sead::Vector3f& getFaceNormal(al::KCPrismData* prism); // 00333A0C
    sead::Vector3f& getEdgeNormal1(al::KCPrismData* prism); // 00333A24
    sead::Vector3f& getEdgeNormal2(al::KCPrismData* prism); // 00333A3C
    sead::Vector3f& getEdgeNormal3(al::KCPrismData* prism); // 00333A54
    bool calcFarthestVertexDistance(); // 001D0750
    bool isBrokenPrism(al::KCPrismData* prism); // 0033383C

    al::KCPrismHeader* mHeader; // 0
    JMapInfo* mAttributeInfo; // 4
    f32 mFarthestVertexDistance; // 8
};

namespace al { void getPrismAttributes(JMapInfoIter* out, al::KCollisionServer* server, al::KCPrismData* prism); } // 003339F8
