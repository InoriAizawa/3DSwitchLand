#include "Library/Nw/ShadowTexture.hpp"

#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/ResCubeTexture.hpp"
#include "Library/Nw/ResShadowTexture.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ShapeSetup.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::cleanupShadowTexture(nw::gfx::ResShadowTexture* texture)
{
    if (!texture || (s32)(0x20000021 & ~texture->mTypeInfo) != 0) texture = NULL;
    nw::gfx::ResShadowTexture* checkedTexture = texture;
    void* textureObject = texture->mTextureObject;
    if (textureObject) {
        s32 imageOffset = texture->mImageOffset;
        s32 image = (s32)(imageOffset == 0 ? NULL : (u8*)texture + imageOffset + 0x38);
        s32 memoryArea = field<s32>(image, 0x1C);
        if (memoryArea != 0) {
            ((void (*)(s32, s32, s32, s32))sNngxDeallocator)(memoryArea, 0x101, (s32)textureObject, field<s32>(image, 0x18));
            field<s32>(image, 0x18) = 0;
        }
        checkedTexture->mTextureObject = NULL;
    }
}

// Sets up the texture that it stands for.
void nw::gfx::setupReferenceTexture(nw::gfx::ResReferenceTexture* texture)
{
    s32 targetOffset;
    nw::gfx::ResPixelBasedImage* image;
    s32 typeInfo;
    for (;;) {
        targetOffset = texture->mTargetOffset;
        typeInfo = field<s32>(targetOffset == 0 ? NULL : (u8*)texture + targetOffset + 0x1C, 0x0);
        if (typeInfo == 0x20000009) {
            nw::gfx::setupCubeTexture(targetOffset == 0 ? NULL : (nw::gfx::ResCubeTexture*)((u8*)texture + targetOffset + 0x1C));
            return;
        }
        if (typeInfo > 0x20000009) break;
        if (typeInfo != 0x20000002 && typeInfo == 0x20000004) {
            texture = targetOffset == 0 ? NULL : (nw::gfx::ResReferenceTexture*)((u8*)texture + targetOffset + 0x1C);
            continue;
        }
        return;
    }
    if (typeInfo - 16 == 0x20000001) {
        void* imageTexture = targetOffset == 0 ? NULL : (u8*)texture + targetOffset + 0x1C;
        void* p2 = imageTexture;
        if (!p2 || (0x20000011 & ~field<s32>(p2, 0x0)) != 0) p2 = NULL;
        void* checkedImageTexture = p2;
        if (field<s32>(p2, 0x2C) != 0) return;
        field<s32>(checkedImageTexture, 0x2C) = (s32)imageTexture;
        s32 imageOffset = field<s32>(checkedImageTexture, 0x38);
        image = imageOffset == 0 ? NULL : (nw::gfx::ResPixelBasedImage*)((u8*)checkedImageTexture + imageOffset + 0x38);
        s32 imageMemoryArea = field<s32>(checkedImageTexture, 0x30);
        if (!image->mAddress) {
            if (imageMemoryArea == 0) imageMemoryArea = 0x2010000;
            nw::gfx::loadTextureImage(imageTexture, image, imageMemoryArea);
            return;
        }
    } else {
        if (typeInfo + (s32)(s32)0xDFFFFFEF != 16) return;
        void* shadowTexture = targetOffset == 0 ? NULL : (u8*)texture + targetOffset + 0x1C;
        void* p5 = shadowTexture;
        if (!p5 || (0x20000021 & ~field<s32>(p5, 0x0)) != 0) p5 = NULL;
        void* checkedShadowTexture = p5;
        if (field<s32>(p5, 0x2C) != 0) return;
        field<s32>(checkedShadowTexture, 0x2C) = (s32)shadowTexture;
        s32 shadowImageOffset = field<s32>(checkedShadowTexture, 0x38);
        s32 shadowMemoryArea = field<s32>(checkedShadowTexture, 0x30);
        image = shadowImageOffset == 0 ? NULL : (nw::gfx::ResPixelBasedImage*)((u8*)checkedShadowTexture + shadowImageOffset + 0x38);
        if (!image->mAddress) {
            if (shadowMemoryArea == 0) shadowMemoryArea = 0x2010000;
            nw::gfx::loadTextureImage(shadowTexture, image, shadowMemoryArea);
            return;
        }
    }
    image->mMemoryArea = 0;
}

nw::gfx::ResTextureCoordinator::ResTextureCoordinator(const nw::gfx::ResTextureCoordinator& other)
{
    mSourceCoordinate = other.mSourceCoordinate;
    mMappingMethod = other.mMappingMethod;
    unk8 = other.unk8;
    mMatrixMode = other.mMatrixMode;
    f32 scaleT = other.mScaleT;
    mScaleS = other.mScaleS;
    mScaleT = scaleT;
    mRotate = other.mRotate;
    f32 translateT = other.mTranslateT;
    mTranslateS = other.mTranslateS;
    mTranslateT = translateT;
    mIsMatrixDirty = other.mIsMatrixDirty;
    mIsEnabled = other.mIsEnabled;
    unk26 = other.unk26;
    nn::math::MTX34Copy(&mMatrix, (sead::Matrix34f*)&other.mMatrix);
}
