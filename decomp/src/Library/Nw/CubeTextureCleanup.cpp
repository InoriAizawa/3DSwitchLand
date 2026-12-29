#include "Library/Nw/CubeTextureCleanup.hpp"

#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/ResCubeTexture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::cleanupCubeTexture(nw::gfx::ResCubeTexture* texture)
{
    if (!texture || (s32)(0x20000009 & ~texture->mTypeInfo) != 0) texture = NULL;
    nw::gfx::ResCubeTexture* checkedTexture = texture;
    void* textureObject = texture->mTextureObject;
    if (textureObject) {
        for (s32 faceIndex = 0; faceIndex < 6; faceIndex++) {
            s32 faceEntry = (s32)((u8*)checkedTexture + (u8)faceIndex * 4);
            s32 imageOffset = field<s32>(faceEntry, 0x38);
            s32 image = imageOffset == 0 ? 0 : imageOffset + faceEntry + 0x38;
            s32 memoryArea = field<s32>(image, 0x1C);
            if (memoryArea != 0) {
                ((void (*)(s32, s32, s32, s32))sNngxDeallocator)(memoryArea, 0x101, (s32)textureObject, field<s32>(image, 0x18));
                field<s32>(image, 0x18) = 0;
            }
        }
        checkedTexture->mTextureObject = NULL;
    }
}
