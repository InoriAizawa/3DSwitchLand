#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointLocalAxisRotator; }
namespace al { class JointLocalAxisRotatorDelegate; }

// 0x10 bytes, as far as is known
class al::JointLocalAxisRotatorDelegate
{
public:
    virtual bool invoke(sead::Matrix34f* mtx, s32 jointIndex); // 003994A0 v00

    al::JointLocalAxisRotator* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
