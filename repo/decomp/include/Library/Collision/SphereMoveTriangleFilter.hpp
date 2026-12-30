#pragma once

#include "Types.hpp"

struct S_0036110C_;
namespace al { class SphereMoveTriangleFilter; }
namespace al { class Triangle; }
namespace al { class TriangleFilterBase; }

// Leaves out the triangles that the moving sphere has already hit, and those that the caller's filter doesn't want.
// 0x418 bytes, as far as is known
class al::SphereMoveTriangleFilter
{
public:
    bool isInvalidTriangle(const al::Triangle& triangle); // 0036110C

    u8 unk0[0x4];
    void** mHitPrisms; // 4
    s32 mMaxHitPrismNum; // 8
    s32 mFirstHitPrismIndex; // C
    s32 mHitPrismNum; // 10
    void* mHitPrismBuffer[256]; // 14
    al::TriangleFilterBase* mFilter; // 414
};

// 0x8 bytes, as far as is known
struct S_0036110C_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};
