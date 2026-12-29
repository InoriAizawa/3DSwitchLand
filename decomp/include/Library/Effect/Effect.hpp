#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001EA1D4_4;
struct S_001EA218_4;
struct S_001EA218_C;
struct S_001EA314;
namespace al { class IUseEffectKeeper; }

// 0x14 bytes, as far as is known
struct S_001EA218_C
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001EA1D4_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EA218_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EA314
{
    s32* unk0; // 0
};

namespace al { void setEffectNamedMtxPtr(al::IUseEffectKeeper* user, const char* effectName, sead::Matrix34f* mtx); } // 001EA314
namespace al { void setEffectFollowPosPtr(al::IUseEffectKeeper* user, const char* name, sead::Vector3f* pos); } // 001EA35C
