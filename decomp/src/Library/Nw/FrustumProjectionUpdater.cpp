#include "Library/Nw/ResFrustumProjectionUpdater.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FrustumProjectionUpdater.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D84A0[];

nw::gfx::ResFrustumProjectionUpdater* nw::gfx::FrustumProjectionUpdater::getResource()
{
    return mResource;
}

nw::gfx::FrustumProjectionUpdater* nw::gfx::FrustumProjectionUpdater::create(nw::os::IAllocator* allocator, nw::gfx::ResFrustumProjectionUpdater* resource)
{
    s32 updater = vcall<s32>(allocator, 0x8, 32, 4);
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<u8>(updater, 0x9) = 0;
        field<f32>(updater, 0xC) = 0.5f;
        field<f32>(updater, 0x10) = 0.5f;
        field<f32>(updater, 0x14) = 0.5f;
        field<f32>(updater, 0x18) = 0.5f;
        field<s32>(updater, 0x0) = (s32)data_003D84A0;
        field<s32>(updater, 0x1C) = (s32)resource;
    }
    return (nw::gfx::FrustumProjectionUpdater*)updater;
}

void nw::gfx::FrustumProjectionUpdater::update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix)
{
    f32 m;
    nw::gfx::ResFrustumProjectionUpdater* resource = mResource;
    f32 height = resource->mHeight;
    f32 centerY = resource->mCenterY;
    f32 halfHeight = height * 0.5f;
    f32 centerX = resource->mCenterX;
    f32 near = resource->mNear;
    f32 halfWidth = height * resource->mAspectRatio * 0.5f;
    f32 far = resource->mFar;
    u8 screenPivot = mScreenPivot;
    s32 pivot = screenPivot;
    s32 comparedPivot = 0;
    if (pivot != comparedPivot) {
        pivot = screenPivot;
        comparedPivot = 4;
    }
    f32 rangeY = centerY + halfHeight - (centerY - halfHeight);
    f32 rangeX = centerX + halfWidth - (centerX - halfWidth);
    f32 inverseDepth = 1.0f / (far - near);
    f32 sumX = centerX + halfWidth + (centerX - halfWidth);
    f32 doubleNear = near * 2.0f;
    projectionMatrix->m[1] = 0.0f;
    f32 inverseRangeX = 1.0f / rangeX;
    f32 sumY = centerY + halfHeight + (centerY - halfHeight);
    f32 inverseRangeY = 1.0f / rangeY;
    projectionMatrix->m[3] = 0.0f;
    projectionMatrix->m[4] = 0.0f;
    projectionMatrix->m[7] = 0.0f;
    projectionMatrix->m[8] = 0.0f;
    projectionMatrix->m[9] = 0.0f;
    projectionMatrix->m[12] = 0.0f;
    projectionMatrix->m[13] = 0.0f;
    projectionMatrix->m[14] = -1.0f;
    projectionMatrix->m[15] = 0.0f;
    projectionMatrix->m[0] = doubleNear * inverseRangeX;
    projectionMatrix->m[2] = sumX * inverseRangeX;
    projectionMatrix->m[5] = doubleNear * inverseRangeY;
    projectionMatrix->m[6] = sumY * inverseRangeY;
    projectionMatrix->m[10] = far * inverseDepth;
    projectionMatrix->m[11] = far * near * inverseDepth;
    if (pivot != comparedPivot) {
        if (screenPivot != 2) {
            if (screenPivot == 3) {
                f32 x13 = -projectionMatrix->m[5];
                f32 x14 = -projectionMatrix->m[6];
                f32 m3 = projectionMatrix->m[0];
                f32 m4 = projectionMatrix->m[1];
                f32 m5 = projectionMatrix->m[2];
                projectionMatrix->m[0] = -0.0f;
                projectionMatrix->m[1] = x13;
                projectionMatrix->m[2] = x14;
                projectionMatrix->m[3] = -0.0f;
                projectionMatrix->m[4] = m3;
                projectionMatrix->m[5] = m4;
                projectionMatrix->m[6] = m5;
                goto L7A;
            }
            f32 x11 = -projectionMatrix->m[0];
            m = projectionMatrix->m[5];
            f32 m2 = projectionMatrix->m[6];
            f32 x12 = -projectionMatrix->m[2];
            projectionMatrix->m[0] = projectionMatrix->m[4];
            projectionMatrix->m[1] = m;
            projectionMatrix->m[2] = m2;
            projectionMatrix->m[4] = x11;
            projectionMatrix->m[5] = -0.0f;
            projectionMatrix->m[6] = x12;
        } else {
            f32 x15 = -projectionMatrix->m[2];
            f32 m6 = projectionMatrix->m[6];
            f32 x16 = -projectionMatrix->m[5];
            projectionMatrix->m[0] = -projectionMatrix->m[0];
            projectionMatrix->m[1] = -0.0f;
            projectionMatrix->m[2] = x15;
            projectionMatrix->m[3] = -0.0f;
            projectionMatrix->m[4] = -0.0f;
            projectionMatrix->m[5] = x16;
            projectionMatrix->m[6] = -m6;
        }
        projectionMatrix->m[7] = -0.0f;
    }
L7A:;
    f32 textureInverseX = 1.0f / rangeX;
    f32 textureScaleS = mTextureScaleS;
    f32 textureScaleT = mTextureScaleT;
    f32 textureTranslateT = mTextureTranslateT;
    f32 textureOffsetS = sumX * textureInverseX * textureScaleS - mTextureTranslateS;
    f32 textureInverseY = 1.0f / rangeY;
    textureProjectionMatrix->m[0][0] = doubleNear * textureInverseX * textureScaleS;
    textureProjectionMatrix->m[0][1] = 0.0f;
    textureProjectionMatrix->m[0][2] = textureOffsetS;
    textureProjectionMatrix->m[0][3] = 0.0f;
    textureProjectionMatrix->m[1][0] = 0.0f;
    textureProjectionMatrix->m[1][1] = doubleNear * textureInverseY * textureScaleT;
    textureProjectionMatrix->m[1][2] = sumY * textureInverseY * textureScaleT - textureTranslateT;
    textureProjectionMatrix->m[1][3] = 0.0f;
    textureProjectionMatrix->m[2][0] = 0.0f;
    textureProjectionMatrix->m[2][1] = 0.0f;
    textureProjectionMatrix->m[2][2] = -1.0f;
    textureProjectionMatrix->m[2][3] = 0.0f;
}

nw::gfx::FrustumProjectionUpdater::~FrustumProjectionUpdater()
{
    if (mIsResourceOwner) {
        nw::gfx::ResFrustumProjectionUpdater* resource = mResource;
        if (resource) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)resource);
        }
    }
}

nw::gfx::ResFrustumProjectionUpdater* nw::gfx::FrustumProjectionUpdater::getConstResource()
{
    return mResource;
}

ProjectionUpdaterKind nw::gfx::FrustumProjectionUpdater::getKind()
{
    return cProjectionUpdaterKind_Frustum;
}
