#include "Library/Nw/TransformBlendOperationAccurateScaleSlerp.hpp"

#include "Library/Nw/BlendOperationTransform.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/TransformAnimInterpolator.hpp"
#include "Types.hpp"

nw::gfx::TransformBlendOperationAccurateScaleSlerp::~TransformBlendOperationAccurateScaleSlerp()
{

}

bool nw::gfx::TransformBlendOperationAccurateScaleSlerp::blend(nw::gfx::CalculatedTransform* out, void* work, nw::gfx::CalculatedTransform* source, f32* weights)
{
    nw::gfx::blendScaleLogarithm(this, out, source, *weights);
    nw::gfx::blendRotateSlerp(this, out, source, weights[1]);
    nw::gfx::blendTranslate(this, out, source, weights[2]);
    return true;
}

bool nw::gfx::TransformBlendOperationAccurateScaleSlerp::normalize(nw::gfx::CalculatedTransform* transform, void* work)
{
    s32 isScaleValid = nw::gfx::convertLogarithmToScale(this, transform);
    return nw::gfx::convertQuaternionToRotation(transform) & isScaleValid;
}
