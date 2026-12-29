#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointLocalTransController; }
namespace al { class JointLocalTransControllerDelegate; }

// 0x10 bytes, as far as is known
class al::JointLocalTransControllerDelegate
{
public:
    JointLocalTransControllerDelegate(al::JointLocalTransController* object, bool (al::JointLocalTransController::*function)(sead::Matrix34f*, s32)) : mObject(object) { *(bool (al::JointLocalTransController::**)(sead::Matrix34f*, s32))&mFunction = function; }
    virtual bool invoke(sead::Matrix34f* mtx, s32 jointIndex); // 0039938C v00

    al::JointLocalTransController* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
