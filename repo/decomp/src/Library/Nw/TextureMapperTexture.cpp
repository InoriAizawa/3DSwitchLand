#include "Library/Nw/TextureMapperTexture.hpp"

#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/ResCubeTexture.hpp"
#include "Library/Nw/ResImageTexture.hpp"
#include "Library/Nw/ResShadowTexture.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::setTextureMapperTexture(nw::gfx::ResTextureMapper** mapper, nw::gfx::ResTexture* texture)
{
    nw::gfx::ResTextureMapper* mapper2 = *mapper;
    u32 typeInfo = texture->mTypeInfo;
    s32 v = 0;
    s32 textureOffset = mapper2->mTextureOffset;
    s32 targetSlot = (s32)(textureOffset != 0 ? (u8*)mapper2 + textureOffset + 0x8 : (u8*)(void*)v) + 0x1C;
    nw::gfx::ResTexture* resolvedTexture = texture;
    if ((s32)typeInfo == 0x20000004) {
        s32 targetOffset = field<s32>(resolvedTexture, 0x1C);
        resolvedTexture = targetOffset == 0 ? (nw::gfx::ResTexture*)v : (nw::gfx::ResTexture*)((u8*)resolvedTexture + targetOffset + 0x1C);
    }
    if (resolvedTexture) {
        field<s32>(targetSlot, 0x0) = (s32)((u8*)resolvedTexture + -targetSlot);
    } else {
        field<s32>(targetSlot, 0x0) = v;
    }
    nw::gfx::ResTextureMapper* mapper3 = *mapper;
    if ((s32)mapper3->mTypeInfo == (s32)(s32)0x80000000) {
        if ((s32)texture->mTypeInfo == 0x20000004) {
            s32 commandTargetOffset = field<s32>(texture, 0x1C);
            s32 v5 = (s32)((u8*)texture + 0x1C);
            if (commandTargetOffset != 0) v = commandTargetOffset + v5;
            texture = (nw::gfx::ResTexture*)v;
        }
        u32 typeInfo2 = texture->mTypeInfo;
        if ((s32)typeInfo2 == 0x20000009) {
            nw::gfx::writeCubeTextureCommands(mapper3, (nw::gfx::ResCubeTexture*)texture);
            return;
        }
        if ((s32)((s32)typeInfo2 - 16) == 0x20000001) {
            nw::gfx::writeImageTextureCommands(mapper3, (nw::gfx::ResImageTexture*)texture);
            return;
        }
        if ((s32)(typeInfo2 + (s32)(s32)0xDFFFFFEF) == 16) nw::gfx::writeShadowTextureCommands(mapper3, (nw::gfx::ResShadowTexture*)texture);
    }
}
