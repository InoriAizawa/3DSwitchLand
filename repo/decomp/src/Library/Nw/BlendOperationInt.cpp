#include "Library/Nw/BlendOperationInt.hpp"

#include "Types.hpp"

void nw::gfx::BlendOperationInt::vf00()
{

}

bool nw::gfx::BlendOperationInt::blend(nw::gfx::AnimResultInt* result, void* work, nw::gfx::AnimResultInt* source, f32* weight)
{
    return true;
}

bool nw::gfx::BlendOperationInt::normalize(nw::gfx::AnimResultInt* result, void* work)
{
    return true;
}

void nw::gfx::BlendOperationInt::copyTargetToResult(nw::gfx::AnimResultInt* result, s32* target)
{
    result->mValue = *target;
    result->mFlags = 1;
}

void nw::gfx::BlendOperationInt::copyResultToTarget(s32* target, nw::gfx::AnimResultInt* result)
{
    *target = result->mValue;
}
