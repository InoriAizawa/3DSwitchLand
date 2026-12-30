#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0026FD68;
struct S_0026FD68_;
struct S_0027003C;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_0026FD68
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027003C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026FD68_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace al { void makeMtxRT(sead::Matrix34f* out, const sead::Vector3f& rotate, const sead::Vector3f& trans); } // 0026FD68
namespace al { bool reboundVecRestrict(sead::Vector3f* velocity, const sead::Vector3f& normal, f32 rate, f32 limit); } // 0026FE3C
namespace al { void addVelocityLimit(al::LiveActor* actor, const sead::Vector3f& velocity, f32 maxSpeed); } // 0026FF2C
namespace al { f32 parallelizeVec(sead::Vector3f* out, const sead::Vector3f& dir, const sead::Vector3f& vec); } // 0026FF98
namespace al { void rotateQuatMoment(sead::Quatf* out, const sead::Quatf& quat, const sead::Vector3f& moment); } // 0026FFF0
namespace al { void calcMomentRollBall(sead::Vector3f* out, const sead::Vector3f& velocity, const sead::Vector3f& up, f32 radius); } // 0027003C
