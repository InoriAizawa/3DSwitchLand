#include "Library/Nw/BlendOperationTexture.hpp"

#include "Types.hpp"

void nw::gfx::BlendOperationTexture::vf00()
{

}

void nw::gfx::BlendOperationTexture::copyTargetToResult(nw::gfx::AnimResultTexture* result, s32* target)
{
    s32 textureOffset = *target;
    s32 texture = (s32)(textureOffset == 0 ? NULL : (u8*)target + textureOffset);
    if (texture != 0) {
        result->mTextureOffset = texture - (s32)&result->mTextureOffset;
    } else {
        result->mTextureOffset = 0;
    }
    result->mFlags = 1;
}

void nw::gfx::BlendOperationTexture::copyResultToTarget(s32* target, nw::gfx::AnimResultTexture* result)
{
    s32 textureOffset = result->mTextureOffset;
    s32 texture = (s32)(textureOffset == 0 ? NULL : (u8*)result + textureOffset + 0x8);
    if (texture != 0) {
        *target = texture - (s32)target;
    } else {
        *target = 0;
    }
}
