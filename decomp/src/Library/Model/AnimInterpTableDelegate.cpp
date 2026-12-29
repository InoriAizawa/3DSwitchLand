#include "Library/Model/AnimInterpTableDelegate.hpp"

#include "Library/Animation/AnimInterpTableStart.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::AnimInterpTableDelegate::invoke(sead::Matrix34f* transform, s32 jointIndex)
{
    al::AnimInterpTable* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 functionAdjustment = mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) return false;
        }
        return pcall<bool>(object, &mFunction, (s32)transform, jointIndex);
    }
    return false;
}
