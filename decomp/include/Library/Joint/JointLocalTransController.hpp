#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointLocalTransController; }

// 0x8 bytes, as far as is known
class al::JointLocalTransController
{
public:
    JointLocalTransController(sead::Vector3f* trans, s32 jointIndex) : mTrans(trans), mJointIndex(jointIndex) {}
    bool calcJoint(sead::Matrix34f* mtx, s32 jointIndex); // 001DDCB0

    sead::Vector3f* mTrans; // 0
    s32 mJointIndex; // 4
};
