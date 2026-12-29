#include "Library/Nw/BlendOperationFloat.hpp"

#include "Types.hpp"

void nw::gfx::BlendOperationFloat::vf00()
{

}

void nw::gfx::BlendOperationFloat::copyTargetToResult(nw::gfx::AnimResultFloat* result, f32* target)
{
    result->mValue = *target;
    result->mFlags = 1;
}

void nw::gfx::BlendOperationFloat::copyResultToTarget(f32* target, nw::gfx::AnimResultFloat* result)
{
    *target = result->mValue;
}

bool nw::gfx::BlendOperationFloat::blend(nw::gfx::AnimResultFloat* result, void* work, nw::gfx::AnimResultFloat* source, f32* weight)
{
    f32 weightedValue = *weight * source->mValue;
    if ((s32)(1 & ~result->mFlags) == 0) {
        result->mValue += weightedValue;
    } else {
        result->mValue = weightedValue;
        result->mFlags |= 1;
    }
    return true;
}
