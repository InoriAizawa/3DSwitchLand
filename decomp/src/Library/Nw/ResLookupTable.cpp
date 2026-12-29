#include "Library/Nw/ResLookupTable.hpp"

#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/LookupTableReference.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::cleanupLookupTable(nw::gfx::ResLookupTable** table)
{
    nw::gfx::ResLookupTable* table2 = *table;
    u32 typeInfo = table2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000000) {
        ((void (*)(s32))sCleanupImageLookupTableFunc)((s32)table2);
        return;
    }
    if ((s32)typeInfo != 0x40000000) return;
    ((void (*)(s32))sCleanupReferenceLookupTableFunc)((s32)table2);
}

s32 nw::gfx::setupLookupTable(nw::gfx::ResLookupTable** table)
{
    nw::gfx::ResLookupTable* table2 = *table;
    s32 v = 0;
    u32 typeInfo = table2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000000) {
        v |= ((s32 (*)(s32))sSetupImageLookupTableFunc)((s32)table2);
    } else if ((s32)typeInfo == 0x40000000) {
        v |= ((s32 (*)(s32))sSetupReferenceLookupTableFunc)((s32)table2);
    }
    return v;
}

s32 nw::gfx::setupLookupTableReference(nw::gfx::ResReferenceLookupTable* reference, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult resolveReferenceResult2;
    nw::gfx::ResolveReferenceResult resolveReferenceResult;
    s32 result = 0;
    if (reference) {
        s32 targetOffset = reference->mTargetOffset;
        s32 target = (s32)(targetOffset == 0 ? (u8*)(void*)result : (u8*)reference + targetOffset + 0xC);
        if (target == 0 || (field<s32>(target, 0x0) & (s32)0x80000000) == 0) target = result;
        if (target == 0) {
            resolveReferenceResult2.mTarget = (void*)result;
            resolveReferenceResult2.mIsResolved = result;
            resolveReferenceResult = nw::gfx::resolveLookupTableReference(reference, file);
            resolveReferenceResult2.assign(&resolveReferenceResult);
            if (!resolveReferenceResult2.mIsResolved) result = (s32)(s32)0x80000004;
        }
    }
    return result;
}
