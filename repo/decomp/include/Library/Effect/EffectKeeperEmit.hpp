#pragma once

#include "Types.hpp"

struct S_001BF984_8;
struct S_001BF9FC;
namespace al { class Effect; }
namespace al { class IUseEffectKeeper; }

// 0x4 bytes, as far as is known
struct S_001BF984_8
{
    al::Effect* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001BF9FC
{
    s32* unk0; // 0
};

namespace al { void deleteEffect(al::IUseEffectKeeper* user, const char* effectName); } // 001BF9FC
