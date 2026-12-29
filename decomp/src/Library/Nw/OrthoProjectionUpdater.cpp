#include "Library/Nw/ResOrthoProjectionUpdater.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/OrthoProjectionUpdater.hpp"
#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D83F0[];

nw::gfx::ResOrthoProjectionUpdater* nw::gfx::OrthoProjectionUpdater::getResource()
{
    return mResource;
}

nw::gfx::OrthoProjectionUpdater* nw::gfx::OrthoProjectionUpdater::create(nw::os::IAllocator* allocator, nw::gfx::ResOrthoProjectionUpdater* resource)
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
        field<s32>(updater, 0x0) = (s32)data_003D83F0;
        field<s32>(updater, 0x1C) = (s32)resource;
    }
    return (nw::gfx::OrthoProjectionUpdater*)updater;
}

void nw::gfx::OrthoProjectionUpdater::update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix)
{
    f32 m5;
    f32 m;
    nw::gfx::ResOrthoProjectionUpdater* resource = mResource;
    f32 height = resource->mHeight;
    f32 centerY = resource->mCenterY;
    f32 halfWidth = height * resource->mAspectRatio * 0.5f;
    f32 halfHeight = height * 0.5f;
    f32 centerX = resource->mCenterX;
    f32 near = resource->mNear;
    u8 screenPivot = mScreenPivot;
    f32 depth = resource->mFar - near;
    s32 pivot = screenPivot;
    s32 comparedPivot = 0;
    if (pivot != comparedPivot) {
        pivot = screenPivot;
        comparedPivot = 4;
    }
    f32 rangeX = centerX + halfWidth - (centerX - halfWidth);
    f32 rangeY = centerY + halfHeight - (centerY - halfHeight);
    f32 inverseDepth = 1.0f / depth;
    f32 negativeSumX = -(centerX + halfWidth + (centerX - halfWidth));
    f32 negativeSumY = -(centerY + halfHeight + (centerY - halfHeight));
    projectionMatrix->m[1] = 0.0f;
    projectionMatrix->m[2] = 0.0f;
    projectionMatrix->m[4] = 0.0f;
    projectionMatrix->m[6] = 0.0f;
    projectionMatrix->m[8] = 0.0f;
    f32 inverseRangeX = 1.0f / rangeX;
    projectionMatrix->m[9] = 0.0f;
    projectionMatrix->m[12] = 0.0f;
    projectionMatrix->m[13] = 0.0f;
    projectionMatrix->m[14] = 0.0f;
    projectionMatrix->m[15] = 1.0f;
    f32 inverseRangeY = 1.0f / rangeY;
    projectionMatrix->m[0] = inverseRangeX * 2.0f;
    projectionMatrix->m[3] = negativeSumX * inverseRangeX;
    projectionMatrix->m[5] = inverseRangeY * 2.0f;
    projectionMatrix->m[7] = negativeSumY * inverseRangeY;
    projectionMatrix->m[10] = inverseDepth;
    projectionMatrix->m[11] = near * inverseDepth;
    if (pivot != comparedPivot) {
        if (screenPivot != 2) {
            m = projectionMatrix->m[0];
            if (screenPivot != 3) {
                f32 m2 = projectionMatrix->m[3];
                f32 m3 = projectionMatrix->m[5];
                f32 m4 = projectionMatrix->m[7];
                projectionMatrix->m[0] = projectionMatrix->m[4];
                m5 = -m2;
                projectionMatrix->m[1] = m3;
                projectionMatrix->m[3] = m4;
                projectionMatrix->m[4] = -m;
                projectionMatrix->m[5] = -0.0f;
                projectionMatrix->m[6] = -0.0f;
            } else {
                f32 x11 = -projectionMatrix->m[5];
                f32 m6 = projectionMatrix->m[1];
                f32 x12 = -projectionMatrix->m[7];
                m5 = projectionMatrix->m[3];
                projectionMatrix->m[0] = -0.0f;
                projectionMatrix->m[1] = x11;
                projectionMatrix->m[2] = -0.0f;
                projectionMatrix->m[3] = x12;
                projectionMatrix->m[4] = m;
                projectionMatrix->m[5] = m6;
            }
            projectionMatrix->m[7] = m5;
        } else {
            f32 m7 = projectionMatrix->m[7];
            f32 x13 = -projectionMatrix->m[3];
            f32 x14 = -projectionMatrix->m[5];
            projectionMatrix->m[0] = -projectionMatrix->m[0];
            projectionMatrix->m[1] = -0.0f;
            projectionMatrix->m[2] = -0.0f;
            projectionMatrix->m[3] = x13;
            projectionMatrix->m[4] = -0.0f;
            projectionMatrix->m[5] = x14;
            projectionMatrix->m[6] = -0.0f;
            projectionMatrix->m[7] = -m7;
        }
    }
    f32 textureInverseX = 1.0f / rangeX;
    f32 textureScaleS = mTextureScaleS;
    f32 textureScaleT = mTextureScaleT;
    f32 textureTranslateT = mTextureTranslateT;
    f32 textureOffsetS = mTextureTranslateS + negativeSumX * textureInverseX * textureScaleS;
    f32 textureInverseY = 1.0f / rangeY;
    textureProjectionMatrix->m[0][0] = textureInverseX * 2.0f * textureScaleS;
    textureProjectionMatrix->m[0][1] = 0.0f;
    textureProjectionMatrix->m[0][2] = 0.0f;
    textureProjectionMatrix->m[0][3] = textureOffsetS;
    textureProjectionMatrix->m[1][0] = 0.0f;
    textureProjectionMatrix->m[1][1] = textureInverseY * 2.0f * textureScaleT;
    textureProjectionMatrix->m[1][2] = 0.0f;
    textureProjectionMatrix->m[1][3] = textureTranslateT + negativeSumY * textureInverseY * textureScaleT;
    textureProjectionMatrix->m[2][0] = 0.0f;
    textureProjectionMatrix->m[2][1] = 0.0f;
    textureProjectionMatrix->m[2][2] = 0.0f;
    textureProjectionMatrix->m[2][3] = 1.0f;
}

nw::gfx::OrthoProjectionUpdater::~OrthoProjectionUpdater()
{
    if (mIsResourceOwner) {
        nw::gfx::ResOrthoProjectionUpdater* resource = mResource;
        if (resource) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)resource);
        }
    }
}

nw::gfx::ResOrthoProjectionUpdater* nw::gfx::OrthoProjectionUpdater::getConstResource()
{
    return mResource;
}

ProjectionUpdaterKind nw::gfx::OrthoProjectionUpdater::getKind()
{
    return cProjectionUpdaterKind_Ortho;
}
