#include "Library/Layout/LayoutStereoCameraMatrix.hpp"

#include "Library/Layout/LayoutStereoCamera.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"

void al::LayoutStereoCamera::calcLeftMatrix(sead::Matrix44f* mtx)
{
    sead::Matrix44f viewMtx;
    nn::math::MTX34Copy((sead::Matrix34f*)&viewMtx, &mViewLeft);
    viewMtx.m[14] = 0.0f;
    viewMtx.m[13] = 0.0f;
    viewMtx.m[12] = 0.0f;
    viewMtx.m[15] = 1.0f;
    nn::math::MTX44Mult(mtx, &mProjectionLeft, &viewMtx);
}

void al::LayoutStereoCamera::calcRightMatrix(sead::Matrix44f* mtx)
{
    sead::Matrix44f viewMtx;
    nn::math::MTX34Copy((sead::Matrix34f*)&viewMtx, &mViewRight);
    viewMtx.m[14] = 0.0f;
    viewMtx.m[13] = 0.0f;
    viewMtx.m[12] = 0.0f;
    viewMtx.m[15] = 1.0f;
    nn::math::MTX44Mult(mtx, &mProjectionRight, &viewMtx);
}

void al::LayoutSystem::update()
{
    mUpperCamera->update();
}
