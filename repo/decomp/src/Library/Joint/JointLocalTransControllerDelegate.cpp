#include "Library/Joint/JointLocalTransControllerDelegate.hpp"

#include "Library/Joint/JointLocalTransController.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::JointLocalTransControllerDelegate::invoke(sead::Matrix34f* mtx, s32 jointIndex)
{
    al::JointLocalTransController* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return false;
        }
        return pcall<bool>(object, &mFunction, (s32)mtx, jointIndex);
    }
    return false;
}
