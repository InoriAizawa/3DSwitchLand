#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0025CA44_14_8;
struct S_0025CA44_14_C;
struct S_0025CA44_4_0;
namespace al { class ArrowCheckInfo; }
namespace al { class ArrowHitInfoPool; }
namespace al { class CollisionParts; }
namespace al { class CollisionPartsKeeperBase; }
namespace al { class LiveActor; }
namespace al { class SphereCheckInfo; }
namespace al { class SphereHitInfoPool; }

// 0x4 bytes, as far as is known
struct S_0025CA44_14_8
{
    S_0025CA44_14_C* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0025CA44_4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0025CA44_14_C
{
    S_0025CA44_14_C* unk0; // 0
};

// 0x4 bytes, as far as is known
class al::CollisionPartsKeeperBase
{
public:
    virtual void endInit() = 0; // v00
    virtual void addCollisionParts(al::CollisionParts* parts) = 0; // v04
    virtual void connectToCollisionPartsList(al::CollisionParts* parts) = 0; // v08
    virtual void disconnectToCollisionPartsList(al::CollisionParts* parts) = 0; // v0C
    virtual s32 vf10() = 0; // v10
    virtual s32 checkStrikeSphere(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info, bool isMovingReaction) = 0; // v14
    virtual s32 checkStrikeArrow(al::ArrowHitInfoPool* pool, const al::ArrowCheckInfo& info) = 0; // v18
    virtual s32 checkStrikeSphereForPlayer(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info) = 0; // v1C
    virtual void movement() = 0; // v20

};

namespace al { void moveToNearestRail(al::LiveActor* actor, const sead::Vector3f& position); } // 0025CAD8
bool isTentenDefeated(al::LiveActor* tenten); // 0025CB04
