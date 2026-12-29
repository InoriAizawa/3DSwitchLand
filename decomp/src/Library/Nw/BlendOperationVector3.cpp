#include "Library/Nw/BlendOperationVector3.hpp"

#include "Library/Nw/AnimResultVector3.hpp"
#include "Library/Nw/BlendOperationVector2.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void nw::gfx::BlendOperationVector3::vf00()
{

}

void nw::gfx::BlendOperationVector3::copyTargetToResult(nw::gfx::AnimResultVector3* result, sead::Vector3f* target)
{
    nw::gfx::copyVectorToResult(this, result, &target->x, 3);
}

void nw::gfx::BlendOperationVector3::copyResultToTarget(sead::Vector3f* target, nw::gfx::AnimResultVector3* result)
{
    nw::gfx::copyResultToVector(this, &target->x, result, 3);
}

bool nw::gfx::BlendOperationVector3::blend(nw::gfx::AnimResultVector3* result, void* work, nw::gfx::AnimResultVector3* source, f32* weight)
{
    nw::gfx::blendVector(this, result, source, 3, *weight);
    return true;
}
