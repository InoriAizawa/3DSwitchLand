#pragma once

#include "Types.hpp"

struct S_00336264;
struct S_00336264_;
namespace al { class CollisionParts; }
namespace al { class CollisionPartsFilterActor; }
namespace al { class LiveActor; }

// 0x124 bytes, as far as is known
struct S_00336264_
{
    u8 unk0[0x120];
    S_00336264* unk120; // 120
};

// 0x2c bytes, as far as is known
struct S_00336264
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// Leaves out the collision parts of one actor.
// 0x8 bytes, as far as is known
class al::CollisionPartsFilterActor
{
public:
    virtual bool isInvalidParts(al::CollisionParts* parts); // 00336264 v00

    al::LiveActor* mActor; // 4
};
