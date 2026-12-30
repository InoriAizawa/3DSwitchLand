#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002805B0;
struct S_002805B0_0;
namespace al { class LiveActor; }
namespace al { class Nerve; }

// 0x4 bytes, as far as is known
struct S_002805B0
{
    S_002805B0_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002805B0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

namespace rp { void appearItem(al::LiveActor* item, const sead::Vector3f& trans, const sead::Quatf& quat, al::Nerve* nerve); } // 002805B0
namespace al { void setNerve(al::LiveActor* actor, al::Nerve* nerve); } // 00280608
