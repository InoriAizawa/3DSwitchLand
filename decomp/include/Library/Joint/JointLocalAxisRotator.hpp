#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointLocalAxisRotator; }

// 0x10 bytes, as far as is known
class al::JointLocalAxisRotator
{
public:
    bool calcJoint(sead::Matrix34f* mtx, s32 jointIndex); // 001E76B8

    void* mModifier; // 0
    f32* mDegree; // 4
    u8 mAxis; // 8
    u8 unk9[0x3];
    s32 mJointIndex; // C
};
