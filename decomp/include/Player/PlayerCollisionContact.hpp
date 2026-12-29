#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00217038_0;
namespace al { class CollisionParts; }

// What was touched on one side; of several hits it keeps the deepest.
// 0x28 bytes, as far as is known
class PlayerCollisionContact
{
public:
    PlayerCollisionContact(); // 00262DF8
    void clear(); // 002D541C
    void update(const sead::Vector3f& normal, al::CollisionParts* collisionParts, s32 floorCode, f32 depth, s32 wallCode, s32 soundCode); // 002D5428
    bool isCollided(); // 0035D6D0
    sead::Vector3f& getNormal(); // 0035D6E0
    al::CollisionParts* getCollisionParts(); // 0035D6D8
    s32 getFloorCode(); // 0035D6B8
    s32 getWallCode(); // 0035D6C0
    s32 getSoundCode(); // 0035D6C8

    S_00217038_0* unk0; // 0
    bool mIsCollided; // 4
    u8 unk5[0x3];
    sead::Vector3f mNormal; // 8
    f32 mDepth; // 14
    al::CollisionParts* mCollisionParts; // 18
    s32 mFloorCode; // 1C
    s32 mWallCode; // 20
    s32 mSoundCode; // 24
};
