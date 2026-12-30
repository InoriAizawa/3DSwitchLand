#pragma once

#include "Types.hpp"

struct S_002794DC;
struct S_002794F0;
struct S_0030A04C_0;
class TentenGeneratorNrvWalk;
class TentenNrvWalk;
namespace al { class ActorInitInfo; }

// 0x8 bytes, as far as is known
struct S_0030A04C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002794F0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002794DC
{
    s32 unk0; // 0
};

namespace al { bool tryGetArg2(f32* arg, const al::ActorInitInfo& info); } // 002794DC
namespace al { bool tryGetArg0(s32* arg, const al::ActorInitInfo& info); } // 002794F0

extern TentenGeneratorNrvWalk sTentenGeneratorNrvWalk;
extern TentenNrvWalk sTentenNrvWalk;
