#include "Library/Nw/BlendOperationBool.hpp"

#include "Types.hpp"

void nw::gfx::BlendOperationBool::vf00()
{

}

void nw::gfx::BlendOperationBool::copyTargetToResult(nw::gfx::AnimResultBool* result, bool* target)
{
    result->mValue = *target;
    result->mFlags = 1;
}

void nw::gfx::BlendOperationBool::copyResultToTarget(bool* target, nw::gfx::AnimResultBool* result)
{
    *target = result->mValue;
}

// True as soon as one of the animations says so.
bool nw::gfx::BlendOperationBool::blend(nw::gfx::AnimResultBool* result, void* work, nw::gfx::AnimResultBool* source, f32* weight)
{
    s32 isFirst = 1 & ~result->mFlags;
    bool value = source->mValue;
    if (isFirst != 0) {
        result->mValue = value;
        result->mFlags |= 1;
    } else {
        s32 blendedValue = result->mValue | value;
        if (blendedValue != 0) blendedValue = 1;
        result->mValue = blendedValue;
    }
    bool resultValue = result->mValue;
    return 1 >= resultValue ? 1 - resultValue : 0;
}
