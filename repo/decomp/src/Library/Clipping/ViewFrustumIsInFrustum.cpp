#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::ViewFrustum::isInFrustum(const sead::Vector3f& position, f32 radius, f32 nearDistance)
{
    return isInFrustumFar(position, radius, nearDistance, mFar);
}
