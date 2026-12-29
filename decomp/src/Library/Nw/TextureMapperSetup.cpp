#include "Library/Nw/TextureMapperSetup.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResCubeTexture.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResImageTexture.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ResShadowTexture.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureMapperTexture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::gfx::setupProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    s32 textureOffset = mapper->mTextureOffset;
    if (textureOffset != 0) textureOffset = (s32)((u8*)mapper + textureOffset + 0x8);
    return nw::gfx::resolveAndSetupTexture(allocator, (nw::gfx::ResTexture*)textureOffset, file);
}

s32 nw::gfx::resolveAndSetupTexture(nw::os::IAllocator* allocator, nw::gfx::ResTexture* texture, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult heldResult;
    nw::gfx::ResolveReferenceResult foundResult;
    nw::gfx::ResTexture* resolvedTexture;
    s32 v = 0;
    s32 result = v;
    if (texture) {
        nw::gfx::ResReferenceTexture* resReferenceTexture = (s32)(0x20000004 & ~texture->mTypeInfo) != 0 ? (nw::gfx::ResReferenceTexture*)v : (nw::gfx::ResReferenceTexture*)texture;
        if (!resReferenceTexture) {
            resolvedTexture = texture;
        } else {
            s32 targetOffset = resReferenceTexture->mTargetOffset;
            s32 target = (s32)(targetOffset == 0 ? (u8*)(void*)v : (u8*)resReferenceTexture + targetOffset + 0x1C);
            if (target == 0) {
                heldResult.mTarget = (void*)v;
                heldResult.mIsResolved = v;
                nw::gfx::resolveTextureReference(&foundResult, resReferenceTexture, file);
                heldResult.assign(&foundResult);
                if (!heldResult.mIsResolved) {
                    result |= (s32)0x80000001;
                    return result;
                }
                resolvedTexture = (nw::gfx::ResTexture*)heldResult.mTarget;
            } else {
                if (targetOffset != 0) v = (s32)((u8*)resReferenceTexture + targetOffset + 0x1C);
                resolvedTexture = (nw::gfx::ResTexture*)v;
            }
        }
        result |= nw::gfx::setupTexture(&resolvedTexture);
    }
    return result;
}

nw::gfx::ResReferenceTexture* nw::gfx::createTextureReference(nw::os::IAllocator* allocator, nw::gfx::ResTexture* texture)
{
    s32 reference;
    s32 otherTargetSlot;
    s32 newTargetOffset;
    s32 memory = vcall<s32>(allocator, 0x8, 32, 4);
    s32 v3 = 0;
    if (memory != 0) {
        field<s32>(memory, 0x0) = 0;
        field<s32>(memory, 0x4) = 0;
        field<s32>(memory, 0x8) = 0;
        field<s32>(memory, 0xC) = 0;
        field<s32>(memory, 0x10) = 0;
        field<s32>(memory, 0x14) = 0;
        field<s32>(memory, 0x18) = 0;
        field<s32>(memory, 0x1C) = 0;
        field<s32>(memory, 0xC) = v3;
        field<s32>(memory, 0x0) = 0x20000004;
        reference = memory;
        field<s32>(reference, 0x18) = v3;
        field<s32>(reference, 0x1C) = v3;
        u32 typeInfo = texture->mTypeInfo;
        if ((s32)typeInfo == 0x20000002) {
            s32 targetSlot = reference + 0x1C;
            if (texture) field<s32>(targetSlot, 0x0) = (s32)((u8*)texture + -targetSlot);
            return (nw::gfx::ResReferenceTexture*)reference;
        }
        if ((s32)typeInfo == 0x20000004) {
            nw::gfx::ResTexture* resTexture = texture ? texture : (nw::gfx::ResTexture*)v3;
            s32 oldTargetOffset = field<s32>(resTexture, 0x1C);
            otherTargetSlot = reference + 0x1C;
            if (oldTargetOffset != 0) v3 = (s32)((u8*)resTexture + oldTargetOffset + 0x1C);
            if (v3 == 0) return (nw::gfx::ResReferenceTexture*)reference;
            newTargetOffset = v3 - otherTargetSlot;
        } else {
            if ((s32)typeInfo == 0x20000009) {
                otherTargetSlot = reference + 0x1C;
                if (!texture) return (nw::gfx::ResReferenceTexture*)reference;
            } else {
                if ((s32)((s32)typeInfo - 16) != 0x20000001) return (nw::gfx::ResReferenceTexture*)reference;
                otherTargetSlot = reference + 0x1C;
                if (!texture) return (nw::gfx::ResReferenceTexture*)reference;
            }
            newTargetOffset = (s32)((u8*)texture + -otherTargetSlot);
        }
        field<s32>(otherTargetSlot, 0x0) = newTargetOffset;
        return (nw::gfx::ResReferenceTexture*)reference;
    }
    reference = v3;
    return (nw::gfx::ResReferenceTexture*)reference;
}

void nw::gfx::writeCubeTextureCommands(nw::gfx::ResTextureMapper* mapper, nw::gfx::ResCubeTexture* texture)
{
    u32* faceCommands;
    mapper->mCommandsSize = 0x38;
    s32 hwFormat = texture->mHwFormat;
    mapper->mCommands[0] &= ~0xF;
    mapper->mCommands[3] &= ~0xFF00000;
    mapper->mCommands[4] &= (s32)0xF800F800;
    mapper->mCommands[5] &= ~0x30;
    mapper->mCommands[6] &= ~0xF0000;
    mapper->mCommands[7] &= (s32)0xF0000000;
    mapper->mCommands[8] = mapper->mCommands[8] >> 0x16 << 0x16;
    mapper->mCommands[9] = mapper->mCommands[9] >> 0x16 << 0x16;
    mapper->mCommands[10] = mapper->mCommands[10] >> 0x16 << 0x16;
    mapper->mCommands[11] = mapper->mCommands[11] >> 0x16 << 0x16;
    mapper->mCommands[12] = mapper->mCommands[12] >> 0x16 << 0x16;
    mapper->mCommands[0] = mapper->mCommands[0] | hwFormat & 0xF;
    mapper->mCommands[3] |= 0x900000;
    s32 sizeCommand = mapper->mCommands[4] | texture->mHeight & 0x7FF;
    mapper->mCommands[4] = sizeCommand;
    mapper->mCommands[4] = sizeCommand | (texture->mWidth & ~0xF800) << 16;
    if (hwFormat == 0xC) mapper->mCommands[5] |= 32;
    s32 samplerOffset = mapper->mSamplerOffset;
    s32 minFilter = (u8)field<s32>(samplerOffset == 0 ? NULL : (u8*)mapper + samplerOffset + 0xC, 0x8);
    if (minFilter != 0 && minFilter != 1) mapper->mCommands[6] = mapper->mCommands[6] | (texture->mMipmapLevelNum - 1 & 0xF) << 16;
    for (s32 faceIndex = 0; faceIndex < 6; faceIndex++) {
        s32 faceEntry = (s32)((u8*)texture + (u8)faceIndex * 4);
        s32 imageOffset = field<s32>(faceEntry, 0x38);
        s32 image = imageOffset == 0 ? 0 : imageOffset + faceEntry + 0x38;
        void* pixels = (void*)field<s32>(image, 0x18);
        if (!pixels) {
            s32 pixelsOffset = field<s32>(image, 0xC);
            pixels = pixelsOffset == 0 ? NULL : (void*)(image + pixelsOffset + 0xC);
        }
        if (faceIndex != 0) {
            s32 physicalAddress = nngxGetPhysicalAddr(pixels);
            faceCommands = &mapper->mCommands[faceIndex];
            faceCommands[7] = (s32)0xE03FFFFF & (u32)physicalAddress >> 3 | faceCommands[7];
        } else {
            s32 firstPhysicalAddress = nngxGetPhysicalAddr(pixels);
            faceCommands = (u32*)(mapper->mCommands[7] | (u32)(firstPhysicalAddress << 1) >> 4);
            mapper->mCommands[7] = (s32)faceCommands;
        }
    }
}

void nw::gfx::writeImageTextureCommands(nw::gfx::ResTextureMapper* mapper, nw::gfx::ResImageTexture* texture)
{
    mapper->mCommandsSize = 32;
    mapper->mCommands[0] &= ~0xF;
    s32 v = 0;
    mapper->mCommands[3] &= ~0xFF00000;
    mapper->mCommands[4] &= (s32)0xF800F800;
    mapper->mCommands[5] &= ~0x30;
    mapper->mCommands[6] &= ~0xF0000;
    mapper->mCommands[7] &= (s32)0xF0000000;
    s32 imageOffset = texture->mImageOffset;
    s32 image = (s32)(imageOffset == 0 ? (u8*)(void*)v : (u8*)texture + imageOffset + 0x38);
    void* pixels = (void*)field<s32>(image, 0x18);
    if (!pixels) {
        s32 pixelsOffset = field<s32>(image, 0xC);
        pixels = pixelsOffset == 0 ? (void*)v : (void*)(image + pixelsOffset + 0xC);
    }
    s32 hwFormat = texture->mHwFormat;
    mapper->mCommands[0] = mapper->mCommands[0] | hwFormat & 0xF;
    mapper->mCommands[3] |= 0x400000;
    mapper->mCommands[1] |= 0xF0000;
    s32 sizeCommand = texture->mHeight & 0x7FF | mapper->mCommands[4];
    mapper->mCommands[4] = sizeCommand;
    mapper->mCommands[4] = sizeCommand | (texture->mWidth & ~0xF800) << 16;
    if (hwFormat == 0xC) mapper->mCommands[5] |= 32;
    s32 samplerOffset = mapper->mSamplerOffset;
    if (samplerOffset != 0) v = (s32)((u8*)mapper + samplerOffset + 0xC);
    s32 minFilter = (u8)field<s32>(v, 0x8);
    if (minFilter != 0 && minFilter != 1) mapper->mCommands[6] = mapper->mCommands[6] | (texture->mMipmapLevelNum - 1 & 0xF) << 16;
    s32 physicalAddress = nngxGetPhysicalAddr(pixels);
    mapper->mCommands[7] = mapper->mCommands[7] | (u32)(physicalAddress << 1) >> 4;
}

void nw::gfx::writeShadowTextureCommands(nw::gfx::ResTextureMapper* mapper, nw::gfx::ResShadowTexture* texture)
{
    s32 biasValue;
    mapper->mCommandsSize = 0x38;
    mapper->mCommands[0] &= ~0xF;
    s32 v = 0;
    mapper->mCommands[3] &= ~0xFF00000;
    mapper->mCommands[4] &= (s32)0xF800F800;
    mapper->mCommands[5] &= ~0x70000030;
    mapper->mCommands[6] &= ~0xF0000;
    mapper->mCommands[7] &= (s32)0xF0000000;
    mapper->mCommands[13] = v;
    s32 imageOffset = texture->mImageOffset;
    s32 image = (s32)(imageOffset == 0 ? (u8*)(void*)v : (u8*)texture + imageOffset + 0x38);
    void* pixels = (void*)field<s32>(image, 0x18);
    if (!pixels) {
        s32 pixelsOffset = field<s32>(image, 0xC);
        pixels = pixelsOffset == 0 ? (void*)v : (void*)(image + pixelsOffset + 0xC);
    }
    mapper->mCommands[0] = texture->mHwFormat & 0xF | mapper->mCommands[0];
    mapper->mCommands[3] |= 0xA00000;
    mapper->mCommands[1] |= 0xF0000;
    s32 sizeCommand = texture->mHeight & 0x7FF | mapper->mCommands[4];
    mapper->mCommands[4] = sizeCommand;
    mapper->mCommands[4] = sizeCommand | (texture->mWidth & ~0xF800) << 16;
    mapper->mCommands[5] |= 0x20000000;
    s32 samplerOffset = mapper->mSamplerOffset;
    if (samplerOffset != 0) v = (s32)((u8*)mapper + samplerOffset + 0xC);
    s32 minFilter = (u8)field<s32>(v, 0x8);
    if (minFilter != 0 && minFilter != 1) mapper->mCommands[6] = mapper->mCommands[6] | (texture->mMipmapLevelNum - 1 & 0xF) << 16;
    s32 physicalAddress = nngxGetPhysicalAddr(pixels);
    mapper->mCommands[7] = mapper->mCommands[7] | (u32)(physicalAddress << 1) >> 4;
    bool isPerspective = texture->mIsPerspective;
    u32 commands = mapper->mCommands[13];
    if (isPerspective) isPerspective = true;
    s32 orthoCommand = commands | isPerspective ^ 1;
    mapper->mCommands[13] = orthoCommand;
    f32 bias = texture->mBias;
    if (!(bias <= 0.0f) && 0xFF != (s32)((u32)(bits(bias) << 1) >> 0x18)) {
        f32 scaledBias = bias * 16777216.0f;
        biasValue = scaledBias < 16777216.0f ? toUInt(scaledBias) : 0xFFFFFF;
    } else {
        biasValue = 0;
    }
    mapper->mCommands[13] = biasValue & 0xFFFFFE | orthoCommand;
}

s32 nw::gfx::setupPixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    s32 textureOffset = mapper->mTextureOffset;
    nw::gfx::ResTexture* texture = textureOffset != 0 ? (nw::gfx::ResTexture*)((u8*)mapper + textureOffset + 0x8) : NULL;
    nw::gfx::ResTexture* resolvedTexture = texture;
    s32 result = nw::gfx::resolveAndSetupTexture(allocator, texture, file);
    if ((result & (s32)0x80000000) >= 0) {
        if ((s32)resolvedTexture->mTypeInfo == 0x20000004) {
            s32 targetOffset = field<s32>(resolvedTexture, 0x1C);
            resolvedTexture = targetOffset == 0 ? NULL : (nw::gfx::ResTexture*)((u8*)resolvedTexture + targetOffset + 0x1C);
        }
        nw::gfx::ResCubeTexture* resCubeTexture = (nw::gfx::ResCubeTexture*)resolvedTexture;
        u32 typeInfo = resolvedTexture->mTypeInfo;
        if ((s32)typeInfo == 0x20000009) {
            nw::gfx::writeCubeTextureCommands(mapper, resCubeTexture);
        } else if ((s32)((s32)typeInfo - 16) == 0x20000001) {
            nw::gfx::writeImageTextureCommands(mapper, (nw::gfx::ResImageTexture*)resCubeTexture);
        } else if ((s32)(typeInfo + (s32)(s32)0xDFFFFFEF) == 16) {
            nw::gfx::writeShadowTextureCommands(mapper, (nw::gfx::ResShadowTexture*)resCubeTexture);
        }
    }
    return result;
}

void nw::gfx::cleanupPixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, s32 unused1, s32 unused2, s32 unused3)
{
    nw::gfx::ResTexture* textureHandle;
    s32 v = 0;
    mapper->mCommands[7] = v;
    s32 textureOffset = mapper->mTextureOffset;
    if (textureOffset != 0) v = (s32)((u8*)mapper + textureOffset + 0x8);
    textureHandle = (nw::gfx::ResTexture*)v;
    if (v != 0) nw::gfx::cleanupTexture(&textureHandle);
}

void nw::gfx::cleanupProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper)
{
    nw::gfx::ResTexture* textureHandle;
    s32 textureOffset = mapper->mTextureOffset;
    s32 texture = (s32)(textureOffset == 0 ? NULL : (u8*)mapper + textureOffset + 0x8);
    textureHandle = (nw::gfx::ResTexture*)texture;
    if (texture != 0) nw::gfx::cleanupTexture(&textureHandle);
}

nw::gfx::ResTextureMapper* nw::gfx::clonePixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator)
{
    s32 samplerOffset;
    s32 sampler;
    void* clone = (void*)vcall<s32>(allocator, 0x8, 0x4C, 4);
    if (!clone) return NULL;
    memcpy(clone, mapper, 0x4C);
    s32 textureOffset = mapper->mTextureOffset;
    nw::gfx::ResTexture* resTexture = textureOffset == 0 ? NULL : (nw::gfx::ResTexture*)((u8*)mapper + textureOffset + 0x8);
    if (resTexture) {
        nw::gfx::ResReferenceTexture* textureReference = nw::gfx::createTextureReference(allocator, resTexture);
        if (!textureReference) goto L35;
        field<s32>(clone, 0x8) = (s32)((u8*)textureReference + -(s32)clone - 0x8);
    }
    samplerOffset = mapper->mSamplerOffset;
    sampler = (s32)(samplerOffset == 0 ? NULL : (u8*)mapper + samplerOffset + 0xC);
    if (sampler == 0 || (field<s32>(sampler, 0x0) & (s32)0x80000000) == 0) sampler = 0;
    if (sampler != 0) {
        s32 samplerClone = vcall<s32>(allocator, 0x8, 32, 4);
        if (samplerClone == 0) goto L35;
        copy<8>((void*)samplerClone, (void*)sampler);
        field<s32>(clone, 0xC) = samplerClone - (s32)((u8*)clone + 0xC);
        field<s32>(samplerClone, 0x4) = (s32)((u8*)clone + -samplerClone - 0x4);
    }
    return (nw::gfx::ResTextureMapper*)clone;
L35:;
    nw::gfx::destroyClonedPixelBasedTextureMapper((nw::gfx::ResTextureMapper*)clone, allocator);
    return NULL;
}

nw::gfx::ResTextureMapper* nw::gfx::cloneProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator)
{
    s32 clone = vcall<s32>(allocator, 0x8, 0xC, 4);
    if (clone == 0) return NULL;
    copy<3>((void*)clone, mapper);
    s32 textureOffset = mapper->mTextureOffset;
    nw::gfx::ResTexture* resTexture = textureOffset == 0 ? NULL : (nw::gfx::ResTexture*)((u8*)mapper + textureOffset + 0x8);
    if (resTexture) {
        nw::gfx::ResReferenceTexture* textureReference = nw::gfx::createTextureReference(allocator, resTexture);
        if (!textureReference) {
            s32 referenceOffset = field<s32>(clone, 0x8);
            s32 oldReference = referenceOffset == 0 ? 0 : clone + referenceOffset + 8;
            if (oldReference != 0) {
                s32 v6 = referenceOffset;
                if (v6 != 0) referenceOffset = referenceOffset + clone + 8;
                if (v6 == 0) referenceOffset = 0;
                vcall<void>(allocator, 0xC, referenceOffset);
            }
            vcall<void>(allocator, 0xC, clone);
            return NULL;
        }
        field<s32>(clone, 0x8) = (s32)((u8*)textureReference + -clone - 0x8);
    }
    return (nw::gfx::ResTextureMapper*)clone;
}

void nw::gfx::destroyClonedPixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator)
{
    s32 samplerOffset = mapper->mSamplerOffset;
    s32 sampler = (s32)(samplerOffset == 0 ? NULL : (u8*)mapper + samplerOffset + 0xC);
    if (sampler != 0) {
        if (samplerOffset != 0) sampler = (s32)((u8*)mapper + samplerOffset + 0xC);
        if (samplerOffset == 0) sampler = 0;
        vcall<void>(allocator, 0xC, sampler);
    }
    s32 textureOffset = mapper->mTextureOffset;
    s32 texture = (s32)(textureOffset == 0 ? NULL : (u8*)mapper + textureOffset + 0x8);
    if (texture != 0) {
        s32 v5 = textureOffset;
        if (v5 != 0) textureOffset = (s32)((u8*)mapper + textureOffset + 0x8);
        if (v5 == 0) textureOffset = 0;
        vcall<void>(allocator, 0xC, textureOffset);
    }
    vcall<void>(allocator, 0xC, (s32)mapper);
}

void nw::gfx::destroyClonedProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator)
{
    s32 textureOffset = mapper->mTextureOffset;
    s32 v = 0;
    s32 texture = (s32)(textureOffset == 0 ? (u8*)(void*)v : (u8*)mapper + textureOffset + 0x8);
    if (texture != 0) {
        if (textureOffset != 0) v = (s32)((u8*)mapper + textureOffset + 0x8);
        vcall<void>(allocator, 0xC, v);
    }
    vcall<void>(allocator, 0xC, (s32)mapper);
}
