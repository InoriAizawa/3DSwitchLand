#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerSphereMoveChecker;
struct S_C_003D17A8_10;
struct S_C_003D17A8_18;
struct S_C_003D17A8_20;
struct S_C_003D17A8_C;
namespace al { class SphereMoveHitInfo; }
namespace al { class Triangle; }

// 0x4 bytes, as far as is known
struct S_C_003D17A8_C
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D17A8_20
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003D17A8_10
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x128 bytes, as far as is known
struct S_C_003D17A8_18
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x118];
};

// Moves a sphere along a line and keeps the hits, sorted from near to far. Used to see whether there is room to stand up.
// 0x24 bytes
class PlayerSphereMoveChecker
{
public:
    PlayerSphereMoveChecker(s32 hitNumMax); // 002D25E4
    virtual bool check(const sead::Vector3f& start, const sead::Vector3f& move, f32 radius); // 002D23AC v00

    s32 mHitNumMax; // 4
    s32 mHitNum; // 8
    f32* mHitDistances; // C
    sead::Vector3f* mHitPositions; // 10
    al::Triangle* mHitTriangles; // 14
    al::SphereMoveHitInfo* mHitInfos; // 18
    s32 unk1C; // 1C
    s32* mSortedIndices; // 20
};
