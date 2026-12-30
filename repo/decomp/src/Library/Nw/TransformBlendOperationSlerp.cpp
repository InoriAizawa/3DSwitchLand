#include "Library/Nw/TransformBlendOperationSlerp.hpp"

#include "Library/Nw/BlendOperationTransform.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/TransformAnimInterpolator.hpp"
#include "Types.hpp"

nw::gfx::TransformBlendOperationSlerp::~TransformBlendOperationSlerp()
{

}

bool nw::gfx::TransformBlendOperationSlerp::blend(nw::gfx::CalculatedTransform* out, void* work, nw::gfx::CalculatedTransform* source, f32* weights)
{
    nw::gfx::blendScale(this, out, source, *weights);
    nw::gfx::blendRotateSlerp(this, out, source, weights[1]);
    nw::gfx::blendTranslate(this, out, source, weights[2]);
    return true;
}

bool nw::gfx::TransformBlendOperationSlerp::normalize(nw::gfx::CalculatedTransform* transform, void* work)
{
    return nw::gfx::convertQuaternionToRotation(transform);
}
