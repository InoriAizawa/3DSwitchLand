#include "Library/Clipping/ClippingJudgeIsOutOfFrustum.hpp"

#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::ClippingJudge::isOutOfFrustum(const sead::Vector3f& position, f32 radius, f32 nearClipDistance)
{
    return mFrustum->isInFrustum(position, radius, nearClipDistance) ^ 1;
}
