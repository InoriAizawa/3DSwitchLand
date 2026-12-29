#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_0026F960;
struct S_0026F960_0;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0026F960
{
    S_0026F960_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_0026F960_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

namespace al { void setVelocityJump(al::LiveActor* actor, f32 speed); } // 0026F768
namespace al { bool rotateVecToVec(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, f32 degree); } // 0026F7AC
f32 acosF(f32 x); // 0026F7F0
namespace al { bool isReverseDirection(const sead::Vector3f& a, const sead::Vector3f& b, f32 tolerance); } // 0026F91C
namespace rp { sead::Vector3f& getPuppetFront(PlayerBindPuppet* puppet); } // 0026F960
