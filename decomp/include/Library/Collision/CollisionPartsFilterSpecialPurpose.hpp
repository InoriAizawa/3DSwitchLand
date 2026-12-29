#pragma once

#include "Types.hpp"

struct S_00336B64;
namespace al { class CollisionParts; }
namespace al { class CollisionPartsFilterSpecialPurpose; }

// 0x128 bytes, as far as is known
struct S_00336B64
{
    u8 unk0[0x124];
    const char* unk124; // 124
};

// Leaves out the collision parts that are for another special purpose than the given one.
// 0x8 bytes, as far as is known
class al::CollisionPartsFilterSpecialPurpose
{
public:
    virtual bool isInvalidParts(al::CollisionParts* parts); // 00336B64 v00

    const char* mSpecialPurpose; // 4
};
