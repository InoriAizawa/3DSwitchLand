#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001DC8A8_C;
struct S_001DC940__14;
struct S_001DC940__8;
struct S_001DC9A0_;
struct S_001DC9A0__C;
namespace al { class JointScaler; }
namespace al { class LiveActor; }
namespace nw { namespace gfx { class CalculatedTransform; } }

// 0x4 bytes, as far as is known
struct S_001DC940__14
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001DC940__8
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001DC9A0__C
{
    s32 unk0; // 0
    al::JointScaler* unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_001DC8A8_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_001DC9A0_
{
    u8 unk0[0xc];
    S_001DC9A0__C* unkC; // C
};

// Scales joints of a model for as long as the switch it was given is on.
// 0x18 bytes, as far as is known
class al::JointScaler
{
public:
    JointScaler(S_001DC9A0_* a1, bool* isValid, s32 maxJointNum); // 001DC9A0
    void addJoint(al::LiveActor* actor, const char* jointName, const sead::Vector3f& scale); // 001DC940
    bool calcJoint(nw::gfx::CalculatedTransform* transform, s32 jointIndex); // 001DC8A8

    S_001DC9A0_* unk0; // 0
    bool* mIsValid; // 4
    s32* mJointIndices; // 8
    sead::Vector3f* mScales; // C
    s32 mMaxJointNum; // 10
    s32 mJointNum; // 14
};
