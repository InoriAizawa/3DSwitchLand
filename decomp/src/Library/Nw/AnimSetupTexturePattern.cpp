#include "Library/Nw/AnimSetupTexturePattern.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::gfx::setupTexturePatternAnimMember(nw::anim::ResTexturePatternAnimMember** member, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult resolveReferenceResult;
    s32 result = 0;
    s32 textureIndex = result;
    if ((*member)->mTextureNum > 0) {
        s32 null = result;
        do {
            nw::anim::ResTexturePatternAnimMember* currentMember = *member;
            s32 texturesOffset = currentMember->mTexturesOffset;
            s32 textureOffsets = (s32)(texturesOffset == 0 ? (u8*)(void*)null : (u8*)currentMember + texturesOffset + 0x14);
            s32 textureOffset = field<s32>(textureOffsets, textureIndex * 4);
            s32 reference = textureOffset == 0 ? null : textureOffsets + (textureIndex << 2) + textureOffset;
            s32 targetOffset = field<s32>(reference, 0x1C);
            s32 isResolved = targetOffset == 0 ? null : reference + targetOffset + 0x1C;
            if (isResolved != 0) isResolved = 1;
            if (isResolved == 0) {
                nw::anim::ResTexturePatternAnimMember* unresolvedMember = *member;
                s32 texturesOffset2 = unresolvedMember->mTexturesOffset;
                s32 referenceOffsets = (s32)(texturesOffset2 == 0 ? (u8*)(void*)null : (u8*)unresolvedMember + texturesOffset2 + 0x14);
                s32 referenceOffset = field<s32>(referenceOffsets, textureIndex * 4);
                nw::gfx::resolveTextureReference(&resolveReferenceResult, referenceOffset != 0 ? (nw::gfx::ResReferenceTexture*)(referenceOffset + (referenceOffsets + (textureIndex << 2))) : (nw::gfx::ResReferenceTexture*)null, file);
                if (!resolveReferenceResult.mIsResolved) result |= (s32)0x80000001;
            }
            textureIndex++;
        } while ((*member)->mTextureNum > textureIndex);
    }
    return result;
}
