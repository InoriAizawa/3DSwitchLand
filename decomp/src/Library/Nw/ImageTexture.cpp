#include "Library/Nw/ImageTexture.hpp"

#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/ResImageTexture.hpp"
#include "Library/Nw/ResShadowTexture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::setupShadowTexture(nw::gfx::ResShadowTexture* texture)
{
    nw::gfx::ResShadowTexture* resShadowTexture = texture && (s32)(0x20000021 & ~texture->mTypeInfo) == 0 ? texture : NULL;
    if (!resShadowTexture->mTextureObject) {
        resShadowTexture->mTextureObject = texture;
        s32 imageOffset = resShadowTexture->mImageOffset;
        u32 memoryArea = resShadowTexture->mMemoryArea;
        nw::gfx::ResPixelBasedImage* resPixelBasedImage = imageOffset == 0 ? NULL : (nw::gfx::ResPixelBasedImage*)((u8*)resShadowTexture + imageOffset + 0x38);
        if (!resPixelBasedImage->mAddress) {
            if ((s32)memoryArea == 0) memoryArea = 0x2010000;
            nw::gfx::loadTextureImage(texture, resPixelBasedImage, memoryArea);
            return;
        }
        resPixelBasedImage->mMemoryArea = 0;
    }
}

void nw::gfx::cleanupImageTexture(nw::gfx::ResImageTexture* texture)
{
    if (!texture || (s32)(0x20000011 & ~texture->mTypeInfo) != 0) texture = NULL;
    nw::gfx::ResImageTexture* checkedTexture = texture;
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
