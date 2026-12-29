#include "Library/Nw/TransformBlendOperationStandard.hpp"

#include "Library/Nw/BlendOperationTransform.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Types.hpp"

nw::gfx::TransformBlendOperationStandard::~TransformBlendOperationStandard()
{

}

bool nw::gfx::TransformBlendOperationStandard::blend(nw::gfx::CalculatedTransform* out, void* work, nw::gfx::CalculatedTransform* source, f32* weights)
{
    nw::gfx::blendScale(this, out, source, *weights);
    nw::gfx::blendRotateMatrix(this, out, source, weights[1]);
    nw::gfx::blendTranslate(this, out, source, weights[2]);
    return true;
}

bool nw::gfx::TransformBlendOperationStandard::normalize(nw::gfx::CalculatedTransform* transform, void* work)
{
    return nw::gfx::orthonormalizeRotation(transform);
}
