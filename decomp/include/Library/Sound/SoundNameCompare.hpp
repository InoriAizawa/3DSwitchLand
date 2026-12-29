#pragma once

#include "Types.hpp"

struct S_001D6F70_10;
struct S_001D6F70_14;
struct S_001D6F70_1C;
struct S_001D6F70_8;
namespace al { class SoundActionInfo; }
namespace al { class SoundEmitterInfo; }
namespace al { class SoundUserInfo; }

// 0x4 bytes, as far as is known
struct S_001D6F70_10
{
    al::SoundEmitterInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D6F70_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001D6F70_1C
{
    al::SoundActionInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D6F70_14
{
    u8 unk0[0x4];
};

namespace al { s32 compareSoundUserInfoName(al::SoundUserInfo* a, al::SoundUserInfo* b); } // 001D6F64
