#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointLookAtController; }
namespace al { class JointLookAtControllerDelegate; }

// 0x10 bytes, as far as is known
class al::JointLookAtControllerDelegate
{
public:
    virtual bool invoke(sead::Matrix34f* mtx, s32 jointIndex); // 003993E8 v00

    al::JointLookAtController* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
