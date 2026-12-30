#pragma once

#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Types.hpp"

namespace al { class IUseNerve; }
namespace al { class LiveActor; }
namespace al { class SphereHitInfo; }

// Where a sphere touches a collision triangle.
// 0x88 bytes, as far as is known
class al::SphereHitInfo
{
public:
    SphereHitInfo(); // 0024CD44
    void calcFixVector(sead::Vector3f* fixVector, sead::Vector3f* fixNormal); // 00331624
    bool isCollisionAtFace(); // 0025C778
    void calcFixVectorNormal(sead::Vector3f* fixVector, sead::Vector3f* fixNormal); // 0026FFC0
    bool isCollisionAtEdge(); // 00337064
    bool isCollisionAtCorner(); // 00337088

    al::Triangle mTriangle; // 0
    f32 mDepth; // 5C
    sead::Vector3f mHitPosition; // 60
    sead::Vector3f mSpherePosition; // 6C
    sead::Vector3f mMovingReaction; // 78
    u8 mHitLocation; // 84
    u8 unk85[0x3];
};

namespace al { bool isNewNerve(al::IUseNerve* user); } // 0025D6C4
namespace rp { bool isMsgFireBallOrBoomerangReflect(u32 msg); } // 0025DA88
namespace rp { bool isMsgBlowDownNoBoomerang(u32 msg); } // 0025DAB4
namespace al { bool isCollidedGroundOrWallEdge(al::LiveActor* actor); } // 0025DAF4
