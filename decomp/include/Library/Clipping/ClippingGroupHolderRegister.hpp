#pragma once

#include "Types.hpp"

struct S_001DC1DC_0;
struct S_001DC1DC_4;
struct S_001DC1DC_4_0_4;
struct S_001DC1DC_4_0_8;
namespace al { class ClippingActorInfo; }
namespace al { class ClippingGroup; }

// 0x4 bytes, as far as is known
struct S_001DC1DC_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001DC1DC_4_0_4
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_001DC1DC_4_0_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001DC1DC_4
{
    al::ClippingGroup* unk0; // 0
};

// Actors that are only turned off together, when the camera sees none of them.
// 0x14 bytes, as far as is known
class al::ClippingGroup
{
public:
    s32 mMaxInfoNum; // 0
    s32 mInfoNum; // 4
    al::ClippingActorInfo** mInfos; // 8
    s32 mGroupId; // C
    bool mIsClipped; // 10
    u8 unk11[0x3];
};
