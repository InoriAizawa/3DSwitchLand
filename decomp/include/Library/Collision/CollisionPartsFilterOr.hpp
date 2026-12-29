#pragma once

#include "Types.hpp"

struct S_C_003D76B4_4;
struct S_C_003D76B4_8;
namespace al { class CollisionParts; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class CollisionPartsFilterOr; }

// 0x4 bytes, as far as is known
struct S_C_003D76B4_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D76B4_8
{
    s32* unk0; // 0
};

// Leaves out what one of two filters doesn't want.
// 0xc bytes, as far as is known
class al::CollisionPartsFilterOr
{
public:
    virtual bool isInvalidParts(al::CollisionParts* parts); // 00336874 v00

    al::CollisionPartsFilterBase* mFilterA; // 4
    al::CollisionPartsFilterBase* mFilterB; // 8
};
