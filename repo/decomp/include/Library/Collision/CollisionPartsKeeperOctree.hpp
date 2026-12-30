#pragma once

#include "Library/Collision/CheckInfoBase.hpp"
#include "Library/Collision/CollisionLocation.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_001677AC_;
struct S_001CFCA8;
struct S_001CFCA8__0;
struct S_001D045C;
struct S_001D045C__0;
struct S_001DE634__0;
struct S_001DE634__8;
struct S_001E0FA4;
struct S_001E0FA4_4;
struct S_001E0FA4__0;
struct S_001E0FA4__8;
struct S_001E502C;
struct S_001E502C_C;
struct S_001E5068_3C;
struct S_001E7748_0;
struct S_001E7748_8;
struct S_001FBC8C;
struct S_002168D0;
struct S_0024336C;
struct S_00331FA0;
struct S_00331FA0_;
struct S_003323BC;
struct S_003323BC_;
struct S_00332EF0_0;
struct S_00333148_0;
struct S_C_003D7558_74;
namespace al { class ArrowCheckInfo; }
namespace al { class ArrowHitInfo; }
namespace al { class ArrowHitInfoPool; }
namespace al { class CollisionParts; }
namespace al { class CollisionPartsKeeperOctree; }
namespace al { class CollisionPartsOctreeNode; }
namespace al { class CollisionPartsOctreePoolNode; }
namespace al { class KCHitInfo; }
namespace al { class KCHitInfoBuffer; }
namespace al { class KCPrismData; }
namespace al { class SphereCheckInfo; }
namespace al { class SphereHitInfo; }
namespace al { class SphereHitInfoPool; }
namespace sead { class BoundBox3f; }

// 0xc bytes, as far as is known
struct S_001677AC_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001CFCA8__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// A ring buffer for the triangles that a check has hit.
// 0x10 bytes, as far as is known
class al::KCHitInfoBuffer
{
public:
    al::KCHitInfo* mBuffer; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mCount; // C
};

// 0xc bytes, as far as is known
class al::KCHitInfo
{
public:
    al::KCPrismData* mPrism; // 0
    f32 mDistance; // 4
    CollisionLocation mLocation; // 8
    u8 unk9[0x3];
};

// 0x4 bytes, as far as is known
struct S_001CFCA8
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001D045C__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001D045C
{
    u8 unk0[0x1];
    S_001CFCA8 unk1; // 1
    u8 unk5[0x3];
};

// 0x10 bytes, as far as is known
struct S_001E502C
{
    u8 unk0[0xc];
    S_001E502C_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001E5068_3C
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
class sead::BoundBox3f
{
public:
    void set(const sead::Vector3f& center, f32 width, f32 height, f32 depth); // 00240DB8

    sead::Vector3f mMin; // 0
    sead::Vector3f mMax; // C
};

// A box of the tree; its eight children have half its size.
// 0x4c bytes, as far as is known
class al::CollisionPartsOctreeNode
{
public:
    al::CollisionPartsOctreeNode* mParent; // 0
    al::CollisionPartsOctreeNode* mChildren[8]; // 4
    sead::BoundBox3f mBox; // 24
    s32 mDepth; // 3C
    sead::ListImpl mPartsList; // 40
};

// 0x4 bytes, as far as is known
struct S_C_003D7558_74
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0024336C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001DE634__8
{
    f32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DE634__0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E0FA4__8
{
    S_001FBC8C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E0FA4__0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00331FA0
{
    s32 unk0; // 0
    s32 unk4; // 4
    al::KCPrismData* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001E7748_8
{
    S_001FBC8C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E7748_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_003323BC
{
    s32 unk0; // 0
    s32 unk4; // 4
    al::KCPrismData* unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00332EF0_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2c bytes, as far as is known
struct S_00333148_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x14];
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x10 bytes, as far as is known
class al::ArrowHitInfoPool
{
public:
    s32 mHitInfoNum; // 0
    s32 mMaxHitInfoNum; // 4
    al::ArrowHitInfo** mHitInfos; // 8
    al::ArrowHitInfo* mFreeHitInfo; // C
};

// 0xc bytes, as far as is known
struct S_001E0FA4_4
{
    u8 unk0[0x4];
    S_001E0FA4_4* unk4; // 4
    S_001FBC8C* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E502C_C
{
    u8 unk0[0x8];
    S_001E502C* unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_002168D0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
class al::SphereHitInfoPool
{
public:
    s32 mHitInfoNum; // 0
    s32 mMaxHitInfoNum; // 4
    al::SphereHitInfo** mHitInfos; // 8
    al::SphereHitInfo* mFreeHitInfo; // C
};

// 0xc bytes, as far as is known
struct S_00331FA0_
{
    s32 unk0; // 0
    sead::Vector3f* unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003323BC_
{
    s32 unk0; // 0
    sead::Vector3f* unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001E0FA4
{
    u8 unk0[0x4];
    S_001E0FA4_4* unk4; // 4
};

// All collision parts of a stage, sorted into a tree of boxes: each part lies in the smallest box that has it whole.
// 0x98 bytes
class al::CollisionPartsKeeperOctree
{
public:
    CollisionPartsKeeperOctree(s32 maxNodeNum, s32 maxDepth); // 001E5310
    virtual void endInit(); // 001E5174 v00
    virtual void addCollisionParts(al::CollisionParts* parts); // 001E4EF4 v04
    virtual void connectToCollisionPartsList(al::CollisionParts* parts); // 001E5010 v08
    virtual void disconnectToCollisionPartsList(al::CollisionParts* parts); // 001E502C v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 checkStrikeSphere(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info, bool isMovingReaction); // 00336394 v14
    virtual s32 checkStrikeArrow(al::ArrowHitInfoPool* pool, const al::ArrowCheckInfo& info); // 0033642C v18
    virtual s32 checkStrikeSphereForPlayer(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info); // 0033650C v1C
    virtual void movement(); // 001E5288 v20
    void updateNode(al::CollisionPartsOctreeNode* node); // 001E5068
    s32 checkSphereNode(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info, al::CollisionPartsOctreeNode* node, s32 isMovingReaction, void* checkList); // 002168D0
    void placeParts(al::CollisionPartsOctreeNode* node, al::CollisionParts* parts); // 002409E0
    bool isInsideBox(al::CollisionParts* parts, const sead::BoundBox3f& box); // 00336300
    s32 checkStrikeArrowNode(al::ArrowHitInfoPool* pool, const al::ArrowCheckInfo& info, al::CollisionPartsOctreeNode* node); // 00336434

    sead::BoundBox3f mBox; // 4
    f32 mBoxSize; // 1C
    al::CollisionPartsOctreeNode mRootNode; // 20
    sead::ListImpl mNodeList; // 6C
    al::CollisionPartsOctreePoolNode* mFreeNodes; // 78
    al::CollisionPartsOctreePoolNode* mNodeBuffer; // 7C
    s32 mMaxNodeNum; // 80
    sead::ListImpl mUnplacedList; // 84
    s32 mMaxDepth; // 90
    bool mIsInitEnd; // 94
    u8 unk95[0x3];
};

// 0x10 bytes, as far as is known
class al::SphereCheckInfo : public al::CheckInfoBase
{
public:
    f32 mRadius; // C
};

// 0x34 bytes, as far as is known
class al::ArrowCheckInfo : public al::CheckInfoBase
{
public:
    sead::Vector3f* mArrow; // C
    sead::Vector3f mEnd; // 10
    sead::BoundBox3f mBox; // 1C
};

namespace al { bool isOutOfSphere(al::CollisionParts* parts, const sead::Vector3f& position, f32 radius); } // 001677AC
namespace al { s32 checkStrikeArrowList(al::ArrowHitInfoPool* pool, sead::ListImpl* partsList, const al::ArrowCheckInfo& info); } // 001DE634
namespace al { s32 checkStrikeSphereList(al::SphereHitInfoPool* pool, sead::ListImpl* partsList, const al::SphereCheckInfo& info, s32 isMovingReaction); } // 001E0FA4
namespace al { s32 checkStrikeSphereForPlayerList(al::SphereHitInfoPool* pool, sead::ListImpl* partsList, const al::SphereCheckInfo& info); } // 001E7748
namespace al { void addToCollisionPartsList(sead::ListImpl* partsList, al::CollisionParts* parts); } // 00240D28
namespace al { bool checkHitSegmentSphere(const sead::Vector3f& center, const sead::Vector3f& start, const sead::Vector3f& end, sead::Vector3f* hitNormal, f32 radius, sead::Vector3f* hitPosition); } // 0024336C
namespace al { bool isInBox(const sead::Vector3f& position, const sead::BoundBox3f& box, f32 margin); } // 002435F0
namespace al { bool isInvalidParts(al::CollisionParts* parts, al::CheckInfoBase* info); } // 00243684

extern al::KCHitInfoBuffer sKCHitInfoBuffer;
