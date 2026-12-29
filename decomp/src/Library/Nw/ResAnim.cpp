#include "Library/Nw/ResAnim.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/AnimSetupTexturePattern.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/TextureMapperSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::gfx::setupAnim(nw::anim::ResAnim** anim, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::anim::ResTexturePatternAnimMember* textureMember;
    s32 memberResult;
    s32 result = 0;
    s32 memberIndex = result;
    if ((*anim)->mMemberNum > 0) {
        s32 v3 = result;
        do {
            nw::anim::ResAnim* anim2 = *anim;
            s32 membersOffset = anim2->mMembersOffset;
            s32 member = (s32)(membersOffset == 0 ? (u8*)(void*)v3 : (u8*)anim2 + membersOffset + 0x1C);
            if (member != 0) {
                s32 v5 = member + (memberIndex << 4);
                s32 v6 = field<s32>(v5, 0x28);
                member = v6 == 0 ? v3 : v5 + v6 + 0x28;
            }
            textureMember = (nw::anim::ResTexturePatternAnimMember*)member;
            if (field<s32>(member, 0x8) != 7) {
                memberResult = v3;
            } else {
                memberResult = nw::gfx::setupTexturePatternAnimMember(&textureMember, allocator, file);
            }
            result |= memberResult;
            memberIndex++;
        } while ((*anim)->mMemberNum > memberIndex);
    }
    return result;
}

void nw::gfx::resolveTextureReference(nw::gfx::ResolveReferenceResult* result, nw::gfx::ResReferenceTexture* reference, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult resolveReferenceResult2;
    nw::gfx::ResolveReferenceResult resolveReferenceResult;
    const char* name;
    s32 found;
    s32 nameOffset = reference->mNameOffset;
    s32 v = 0;
    if (nameOffset != 0) name = (const char*)((u8*)reference + nameOffset + 0x18);
    s32 texturesOffset = file->mTexturesOffset;
    if (nameOffset == 0) name = (const char*)v;
    s32 textures = (s32)(texturesOffset == 0 ? (u8*)(void*)v : (u8*)file + texturesOffset + 0x28);
    const char* p = (const char*)textures;
    s32 v3 = 0;
    if ((u32)(s32)p != (u32)v3) {
        p = name;
        v3 = 0;
    }
    s32 isResolved = v;
    field<s32>(&resolveReferenceResult, 0x4) = textures;
    if ((u32)(s32)p != (u32)v3) {
        nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode((nw::ut::ResDictionary**)&resolveReferenceResult.mIsResolved, name, strlen(name));
        if (resDictionaryNode) {
            s32 v8 = field<s32>(resDictionaryNode, 0xC);
            found = (s32)(v8 == 0 ? (u8*)(void*)v : (u8*)resDictionaryNode + v8 + 0xC);
            goto L24;
        }
    }
    found = 0;
L24:;
    s32 v9 = found;
    if (v9 != 0) {
        nw::gfx::ResReferenceTexture* nextReference = (0x20000004 & ~field<s32>(found, 0x0)) != 0 ? (nw::gfx::ResReferenceTexture*)v : (nw::gfx::ResReferenceTexture*)found;
        if (!nextReference) {
            reference->mTargetOffset = found - (s32)&reference->mTargetOffset;
        } else {
            resolveReferenceResult2.mTarget = (void*)v;
            resolveReferenceResult2.mIsResolved = v;
            nw::gfx::resolveTextureReference(&resolveReferenceResult, nextReference, file);
            resolveReferenceResult2.assign(&resolveReferenceResult);
            if (!resolveReferenceResult2.mIsResolved) goto L40;
            void* target = resolveReferenceResult2.mTarget;
            if (target) {
                reference->mTargetOffset = (s32)((u8*)target + -(s32)reference - 0x1C);
            } else {
                reference->mTargetOffset = v;
            }
        }
        isResolved = 1;
    }
L40:;
    s32 targetOffset = reference->mTargetOffset;
    if (targetOffset != 0) v = (s32)((u8*)reference + targetOffset + 0x1C);
    result->mTarget = (void*)v;
    result->mIsResolved = isResolved;
}

// A table that is no reference is its own result.
nw::gfx::ResImageLookupTable* nw::gfx::dereferenceLookupTable(nw::gfx::ResReferenceLookupTable** table)
{
    nw::gfx::ResReferenceLookupTable* table2 = *table;
    u32 typeInfo = table2->mTypeInfo;
    if ((s32)typeInfo != (s32)(s32)0x80000000) {
        s32 v = 0;
        if ((s32)typeInfo == 0x40000000) {
            s32 targetOffset = table2->mTargetOffset;
            s32* p = &table2->mTargetOffset;
            if (targetOffset != 0) v = (s32)((u8*)p + targetOffset);
        }
        table2 = (nw::gfx::ResReferenceLookupTable*)v;
    }
    return (nw::gfx::ResImageLookupTable*)table2;
}

// The linker took the copy of nw::snd::internal::AdshrCurve (a note's envelope) for the same function: its last byte is a number, so the flag is copied as one.
void nw::gfx::ResolveReferenceResult::assign(nw::gfx::ResolveReferenceResult* other)
{
    mTarget = other->mTarget;
    (u8&)mIsResolved = (u8&)other->mIsResolved;
}
