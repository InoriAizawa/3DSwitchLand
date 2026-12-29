#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerArrowChecker;
class PlayerCollisionContact;
class PlayerCollisionHit;
class PlayerFrontWallInfo;
class PlayerGroundDepthList;
class PlayerGroundFollower;
class PlayerProperty;
class PlayerWallDirFilter;
struct S_001511C0_28;
struct S_00217038_0;
struct S_00328320_10_0;
namespace al { class CollisionParts; }

// 0x20 bytes, as far as is known
struct S_00217038_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_001511C0_28
{
    u8 unk0[0x4];
};

// Carries the player along with the ground that moves or turns below.
// 0x4 bytes, as far as is known
class PlayerGroundFollower
{
public:
    void follow(PlayerProperty* property, sead::Vector3f* outVelocity, sead::Vector3f* outRotateMove, sead::Vector3f* outRotateAxis, al::CollisionParts* ground); // 0019821C

    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00328320_10_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
class PlayerWallDirFilter
{
public:
    bool isPass(const sead::Vector3f& normal); // 0032C744

    u8 unk0[0x4];
    sead::Vector3f* mDir; // 4
};

// The upright wall that the player faces most directly.
// 0x20 bytes, as far as is known
class PlayerFrontWallInfo
{
public:
    PlayerFrontWallInfo(); // 0018A808
    void clear(); // 0018A66C
    void update(PlayerProperty* property, const sead::Vector3f& pos, const sead::Vector3f& normal, s32 wallCode); // 0018A678

    bool mIsExist; // 0
    u8 unk1[0x3];
    sead::Vector3f mPosition; // 4
    sead::Vector3f mNormal; // 10
    f32 mFrontDot; // 1C
};

// What the player's collision touched; floor code 1 hurts.
// 0x1c bytes, as far as is known
class PlayerCollisionHit
{
public:
    sead::Vector3f mNormal; // 0
    s32 mFloorCode; // C
    s32 mWallCode; // 10
    s32 mSoundCode; // 14
    al::CollisionParts* mCollisionParts; // 18
};

// How deep up to five arrows reach into the ground.
// 0x2c bytes, as far as is known
class PlayerGroundDepthList
{
public:
    f32 calcDepth(); // 00262E38

    f32 mDepths[5]; // 0
    al::CollisionParts* mCollisionParts[5]; // 14
    u32 mNum; // 28
};

namespace rp { bool isDirAlongFront(const sead::Vector3f& dir, const sead::Vector3f& front); } // 0018F3BC
namespace rp { bool isDirAgainstFront(const sead::Vector3f& dir, const sead::Vector3f& front); } // 0018F3FC
namespace rp { bool isWallBehindPlayer(PlayerProperty* property, PlayerArrowChecker* arrowChecker); } // 0018F494
namespace rp { void calcPlayerLowerSpherePos(sead::Vector3f* outPos, const sead::Vector3f& pos, const sead::Vector3f& up); } // 0018F584
namespace rp { void calcPlayerUpperSpherePos(sead::Vector3f* outPos, const sead::Vector3f& pos, const sead::Vector3f& up); } // 0018F5E8
namespace rp { bool checkPlayerWallWholeBody(PlayerProperty* property, PlayerArrowChecker* arrowChecker, const sead::Vector3f& arrow, PlayerWallDirFilter* filter); } // 0018F66C
namespace rp { f32 getPlayerBodyHeight(); } // 0018F8DC
namespace rp { void copyPlayerCollisionHit(PlayerCollisionHit* hit, PlayerCollisionContact* contact); } // 00217038
namespace rp { s32 findNearestArrowHit(PlayerArrowChecker* arrowChecker, const sead::Vector3f& pos); } // 0025541C
namespace rp { f32 getPlayerBodyRadius(); } // 00262FC8
namespace al { void calcMtxRotateAxis(sead::Vector3f* outAxis, const sead::Matrix34f& mtx); } // 0027D590
