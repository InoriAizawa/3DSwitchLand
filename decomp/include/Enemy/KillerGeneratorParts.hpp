#pragma once

#include "Types.hpp"

class KillerGeneratorNrvFirstGenerate;
class KillerGeneratorNrvGenerate;
struct S_0011CB5C_0;
struct S_001BD078;
namespace al { class ActorInitInfo; }

// 0x18 bytes, as far as is known
struct S_0011CB5C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001BD078
{
    s32 unk0; // 0
};

namespace al { bool tryGetArg8(s32* arg, const al::ActorInitInfo& info); } // 001BD078

extern KillerGeneratorNrvFirstGenerate sKillerGeneratorNrvFirstGenerate;
extern KillerGeneratorNrvGenerate sKillerGeneratorNrvGenerate;
