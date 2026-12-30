#include "Library/Nw/Matrix44f.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/PerspectiveProjectionUpdater.hpp"
#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern f32 sDefaultNear;
extern f32 sDefaultFar;
extern f32 sDefaultFovy;
extern f32 sDefaultAspectRatio;
extern u8 data_003D852C[];

nw::gfx::ResPerspectiveProjectionUpdater* nw::gfx::PerspectiveProjectionUpdater::getResource()
{
    return mResource;
}

nw::gfx::PerspectiveProjectionUpdater* nw::gfx::PerspectiveProjectionUpdater::createDynamic(nw::os::IAllocator* allocator)
{
    s32 updater = vcall<s32>(allocator, 0x8, 32, 4);
    s32 clearedByte = vcall<s32>(allocator, 0x8, 0x14, 4);
    s32 resource = clearedByte;
    s32 i = 0x14;
    do {
        i--;
        field<u8>(clearedByte, 0x0) = 0;
        clearedByte++;
    } while (i != 0);
    if (resource != 0) {
        field<s32>(resource, 0x0) = 0;
        field<s32>(resource, 0x4) = 0;
        field<s32>(resource, 0x8) = 0;
        field<s32>(resource, 0xC) = 0;
        field<s32>(resource, 0x10) = 0;
    }
    field<s32>(resource, 0x0) = 0x20000000;
    field<f32>(resource, 0x4) = sDefaultNear;
    field<f32>(resource, 0x8) = sDefaultFar;
    field<f32>(resource, 0x10) = sDefaultFovy;
    field<f32>(resource, 0xC) = sDefaultAspectRatio;
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<u8>(updater, 0x9) = 1;
        field<f32>(updater, 0xC) = 0.5f;
        field<f32>(updater, 0x10) = 0.5f;
        field<f32>(updater, 0x14) = 0.5f;
        field<f32>(updater, 0x18) = 0.5f;
        field<s32>(updater, 0x0) = (s32)data_003D852C;
        field<s32>(updater, 0x1C) = resource;
    }
    return (nw::gfx::PerspectiveProjectionUpdater*)updater;
}

nw::gfx::PerspectiveProjectionUpdater* nw::gfx::PerspectiveProjectionUpdater::create(nw::os::IAllocator* allocator, nw::gfx::ResPerspectiveProjectionUpdater* resource)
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
        field<s32>(updater, 0x0) = (s32)data_003D852C;
        field<s32>(updater, 0x1C) = (s32)resource;
    }
    return (nw::gfx::PerspectiveProjectionUpdater*)updater;
}

void nw::gfx::PerspectiveProjectionUpdater::update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix)
{
    f32 cosValue;
    f32 sinValue;
    f32 m;
    nw::gfx::ResPerspectiveProjectionUpdater* resource = mResource;
    u8 screenPivot = mScreenPivot;
    f32 aspectRatio = resource->mAspectRatio;
    f32 near = resource->mNear;
    f32 far = resource->mFar;
    f32 halfFovyIndex = resource->mFovy * 0.5f * 40.743664f;
    nw::math::SinCosFIdx(&sinValue, &cosValue, halfFovyIndex);
    f32 cotangent = cosValue / sinValue;
    s32 pivot = screenPivot;
    s32 comparedPivot = 0;
    if (pivot != comparedPivot) {
        pivot = screenPivot;
        comparedPivot = 4;
    }
    f32 inverseDepth = 1.0f / (far - near);
    projectionMatrix->m[1] = 0.0f;
    projectionMatrix->m[2] = 0.0f;
    projectionMatrix->m[3] = 0.0f;
    projectionMatrix->m[4] = 0.0f;
    projectionMatrix->m[6] = 0.0f;
    projectionMatrix->m[7] = 0.0f;
    projectionMatrix->m[8] = 0.0f;
    projectionMatrix->m[9] = 0.0f;
    projectionMatrix->m[12] = 0.0f;
    projectionMatrix->m[13] = 0.0f;
    projectionMatrix->m[14] = -1.0f;
    projectionMatrix->m[15] = 0.0f;
    projectionMatrix->m[0] = cotangent / aspectRatio;
    projectionMatrix->m[5] = cotangent;
    projectionMatrix->m[10] = far * inverseDepth;
    projectionMatrix->m[11] = far * near * inverseDepth;
    if (pivot != comparedPivot) {
        if (screenPivot != 2) {
            m = projectionMatrix->m[0];
            if (screenPivot == 3) {
                f32 x7 = -projectionMatrix->m[5];
                f32 m3 = projectionMatrix->m[1];
                projectionMatrix->m[0] = -0.0f;
                projectionMatrix->m[1] = x7;
                projectionMatrix->m[2] = -0.0f;
                projectionMatrix->m[3] = -0.0f;
                projectionMatrix->m[4] = m;
                projectionMatrix->m[5] = m3;
                goto L62;
            }
            f32 m2 = projectionMatrix->m[5];
            projectionMatrix->m[0] = projectionMatrix->m[4];
            projectionMatrix->m[1] = m2;
            projectionMatrix->m[4] = -m;
            projectionMatrix->m[5] = -0.0f;
            projectionMatrix->m[6] = -0.0f;
        } else {
            f32 x8 = -projectionMatrix->m[5];
            projectionMatrix->m[0] = -projectionMatrix->m[0];
            projectionMatrix->m[1] = -0.0f;
            projectionMatrix->m[2] = -0.0f;
            projectionMatrix->m[3] = -0.0f;
            projectionMatrix->m[4] = -0.0f;
            projectionMatrix->m[5] = x8;
            projectionMatrix->m[6] = -0.0f;
        }
        projectionMatrix->m[7] = -0.0f;
    }
L62:;
    f32 textureScaleS = mTextureScaleS;
    f32 textureScaleT = mTextureScaleT;
    f32 textureTranslateS = mTextureTranslateS;
    f32 textureTranslateT = mTextureTranslateT;
    f32 textureCotangent = 1.0f / tanF(halfFovyIndex * 0.024543693f);
    textureProjectionMatrix->m[0][0] = textureCotangent / aspectRatio * textureScaleS;
    textureProjectionMatrix->m[0][1] = 0.0f;
    textureProjectionMatrix->m[0][2] = -textureTranslateS;
    textureProjectionMatrix->m[0][3] = 0.0f;
    textureProjectionMatrix->m[1][0] = 0.0f;
    textureProjectionMatrix->m[1][1] = textureCotangent * textureScaleT;
    textureProjectionMatrix->m[1][2] = -textureTranslateT;
    textureProjectionMatrix->m[1][3] = 0.0f;
    textureProjectionMatrix->m[2][0] = 0.0f;
    textureProjectionMatrix->m[2][1] = 0.0f;
    textureProjectionMatrix->m[2][2] = -1.0f;
    textureProjectionMatrix->m[2][3] = 0.0f;
}

nw::gfx::PerspectiveProjectionUpdater::~PerspectiveProjectionUpdater()
{
    if (mIsResourceOwner) {
        nw::gfx::ResPerspectiveProjectionUpdater* resource = mResource;
        if (resource) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)resource);
        }
    }
}

nw::gfx::ResPerspectiveProjectionUpdater* nw::gfx::PerspectiveProjectionUpdater::getConstResource()
{
    return mResource;
}

ProjectionUpdaterKind nw::gfx::PerspectiveProjectionUpdater::getKind()
{
    return cProjectionUpdaterKind_Perspective;
}
