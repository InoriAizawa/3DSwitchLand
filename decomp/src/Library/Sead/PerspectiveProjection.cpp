#include "Library/Sead/PerspectiveProjection.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/ViewportParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::PerspectiveProjection::PerspectiveProjection()
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mAspect = 1.3333334f;
    mNear = 1.0f;
    mFar = 10000.0f;
    copy<2>(&mOffsetX, (void*)&sead::Vector2f::zero);
    mFovy = 0.7853982f;
    mFovySin = sinF(0.3926991f);
    mFovyCos = cosF(0.3926991f);
    mFovyTan = tanF(0.3926991f);
    mIsDirty = true;
}

void sead::PerspectiveProjection::updateMatrix(sead::Matrix44f* out)
{
    f32 near = mNear;
    f32 height = near * mFovyTan * 2.0f;
    f32 width = height * mAspect;
    f32 centerX = mOffsetX * width;
    f32 x4 = width * 0.5f;
    f32 centerY = mOffsetY * height;
    f32 halfHeight = height * 0.5f;
    f32 invWidth = 1.0f / (x4 + centerX - (centerX - x4));
    out->m[0] = near * (invWidth * 2.0f);
    out->m[1] = 0.0f;
    out->m[2] = (x4 + centerX + (centerX - x4)) * invWidth;
    f32 invHeight = 1.0f / (halfHeight + centerY - (centerY - halfHeight));
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    out->m[5] = mNear * (invHeight * 2.0f);
    out->m[6] = (halfHeight + centerY + (centerY - halfHeight)) * invHeight;
    out->m[7] = 0.0f;
    f32 far = mFar;
    f32 nearDistance = mNear;
    out->m[8] = 0.0f;
    out->m[9] = 0.0f;
    f32 x9 = 1.0f / (far - nearDistance);
    out->m[10] = -(mFar * x9);
    out->m[11] = -(mFar * mNear * x9);
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = -1.0f;
    out->m[15] = 0.0f;
}

s32 sead::PerspectiveProjection::getProjectionType()
{
    return 0;
}
