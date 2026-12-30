#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/OrthoCameraTypes.hpp"
#include "Library/Sead/OrthoProjectionTypes.hpp"
#include "Types.hpp"

sead::OrthoCamera::OrthoCamera(sead::OrthoProjection* projection)
{
    f32 right = projection->mRight;
    f32 near = projection->mNear;
    f32 centerX = (projection->mLeft + right) * 0.5f;
    f32 centerY = (projection->mTop + projection->mBottom) * 0.5f;
    f32 top = projection->mTop;
    f32 bottom = projection->mBottom;
    f32 horizontalSum = projection->mLeft + right;
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix34);
    mPos.z = near;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mPos.x = centerX;
    mPos.y = centerY;
    mAt.x = horizontalSum * 0.5f;
    mAt.y = (top + bottom) * 0.5f;
    mAt.z = near - 1.0f;
    mUp.normalize();
}
