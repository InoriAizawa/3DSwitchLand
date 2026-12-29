#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/OrthoProjectionTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sead/ViewportParts.hpp"
#include "Types.hpp"

sead::OrthoProjection::OrthoProjection(f32 near, f32 far, const sead::Viewport& viewport)
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mNear = near;
    mFar = far;
    mTop = (viewport.mMaxY - viewport.mMinY) * 0.5f;
    mBottom = -((viewport.mMaxY - viewport.mMinY) * 0.5f);
    mLeft = -((viewport.mMaxX - viewport.mMinX) * 0.5f);
    mRight = (viewport.mMaxX - viewport.mMinX) * 0.5f;
    mDevicePosture = viewport.mDevicePosture;
}

void sead::OrthoProjection::updateMatrix(sead::Matrix44f* out)
{
    f32 right = mRight;
    f32 offsetX = -((mLeft + right) * 0.5f);
    f32 x2 = (right - mLeft) * 0.5f;
    f32 offsetY = -((mTop + mBottom) * 0.5f);
    out->m[0] = 1.0f / x2;
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[3] = offsetX / x2;
    f32 top = mTop;
    f32 bottom = mBottom;
    out->m[4] = 0.0f;
    f32 halfHeight = (top - bottom) * 0.5f;
    out->m[5] = 1.0f / halfHeight;
    out->m[6] = 0.0f;
    out->m[7] = offsetY / halfHeight;
    f32 far = mFar;
    f32 near = mNear;
    out->m[8] = 0.0f;
    out->m[9] = 0.0f;
    f32 inverseDepth = 1.0f / (far - near);
    out->m[10] = -inverseDepth;
    out->m[11] = -(mNear * inverseDepth);
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = 0.0f;
    out->m[15] = 1.0f;
}

s32 sead::OrthoProjection::getProjectionType()
{
    return 1;
}
