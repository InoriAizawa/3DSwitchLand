#include "Library/Model/JointScalerDelegate.hpp"

#include "Library/Model/JointScaler.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::JointScalerDelegate::invoke(nw::gfx::CalculatedTransform* transform, s32 jointIndex)
{
    al::JointScaler* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return false;
        }
        return pcall<bool>(object, &mFunction, (s32)transform, jointIndex);
    }
    return false;
}
