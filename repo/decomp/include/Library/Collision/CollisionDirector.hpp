#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ArrowHitInfo; }
namespace al { class ArrowHitInfoPool; }
namespace al { class CollisionDirector; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class CollisionPartsKeeperBase; }
namespace al { class SphereHitInfo; }
namespace al { class SphereHitInfoPool; }
namespace al { class TriangleFilterBase; }

// This is al::CollisionDirector, with its table.
// 0x1c bytes
class al::CollisionDirector
{
public:
    CollisionDirector(); // 001D4504
    virtual void execute(); // 001D44E8 v00
    virtual void draw() {} // 00330448, v04
    void getSphereHitInfoBuffer(al::SphereHitInfo** hitInfos, u32* maxHitInfoNum); // 001D44C4
    al::SphereHitInfo* getStrikeSphereInfo(s32 index); // 001D43D4
    s32 checkStrikeSphere(const sead::Vector3f& position, bool isMovingReaction, f32 radius); // 0025CA44
    s32 checkStrikeArrow(const sead::Vector3f& start, const sead::Vector3f& dir); // 001D41F8
    al::ArrowHitInfo* getStrikeArrowInfo(s32 index); // 0025C9E0
    void endInit(); // 001D44D8
    s32 checkStrikeSphere(const sead::Vector3f& center, f32 radius); // 001D4434

    al::CollisionPartsKeeperBase* mPartsKeeper; // 4
    al::CollisionPartsFilterBase* mPartsFilter; // 8
    al::TriangleFilterBase* mTriangleFilter; // C
    al::ArrowHitInfoPool* mArrowHitInfoPool; // 10
    al::SphereHitInfoPool* mSphereHitInfoPool; // 14
    al::SphereHitInfo* mSphereHitInfoBuffer; // 18
};
