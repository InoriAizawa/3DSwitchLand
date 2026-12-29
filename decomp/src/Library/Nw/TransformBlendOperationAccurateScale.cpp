#include "Library/Nw/TransformBlendOperationAccurateScale.hpp"

#include "Library/Nw/BlendOperationTransform.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Types.hpp"

nw::gfx::TransformBlendOperationAccurateScale::~TransformBlendOperationAccurateScale()
{

}

bool nw::gfx::TransformBlendOperationAccurateScale::blend(nw::gfx::CalculatedTransform* out, void* work, nw::gfx::CalculatedTransform* source, f32* weights)
{
    nw::gfx::blendScaleLogarithm(this, out, source, *weights);
    nw::gfx::blendRotateMatrix(this, out, source, weights[1]);
    nw::gfx::blendTranslate(this, out, source, weights[2]);
    return true;
}

bool nw::gfx::TransformBlendOperationAccurateScale::normalize(nw::gfx::CalculatedTransform* transform, void* work)
{
    s32 isScaleValid = nw::gfx::convertLogarithmToScale(this, transform);
    return nw::gfx::orthonormalizeRotation(transform) & isScaleValid;
}
