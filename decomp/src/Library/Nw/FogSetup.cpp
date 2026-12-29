#include "Library/Nw/FogSetup.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Types.hpp"

s32 nw::gfx::setupFog(nw::gfx::ResFog** fog, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResLookupTable* lookupTableHandle;
    s32 tableResult = 0;
    nw::gfx::ResFog* fog2 = *fog;
    s32 lookupTableOffset = fog2->mLookupTableOffset;
    nw::gfx::ResReferenceLookupTable* reference = lookupTableOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)tableResult : (nw::gfx::ResReferenceLookupTable*)((u8*)fog2 + lookupTableOffset + 0xC4);
    if (!reference || (s32)(reference->mTypeInfo & 0x40000000) == 0) reference = (nw::gfx::ResReferenceLookupTable*)tableResult;
    s32 referenceResult = nw::gfx::setupLookupTableReference(reference, file);
    if ((referenceResult >> 0x1F) + 1 != 0) {
        nw::gfx::ResFog* fog3 = *fog;
        s32 lookupTableOffset2 = fog3->mLookupTableOffset;
        lookupTableHandle = lookupTableOffset2 == 0 ? (nw::gfx::ResLookupTable*)tableResult : (nw::gfx::ResLookupTable*)((u8*)fog3 + lookupTableOffset2 + 0xC4);
        tableResult |= nw::gfx::setupLookupTable(&lookupTableHandle);
    }
    return referenceResult | tableResult;
}
