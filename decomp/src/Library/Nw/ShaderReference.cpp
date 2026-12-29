#include "Library/Nw/ShaderReference.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::resolveShaderReferenceInFile(nw::gfx::ResolveReferenceResult* result, nw::gfx::ResReferenceShader* reference, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult heldResult;
    nw::gfx::ResolveReferenceResult foundResult;
    const char* shaderName;
    s32 shader;
    s32 nameOffset = reference->mNameOffset;
    s32 v = 0;
    if (nameOffset != 0) shaderName = (const char*)((u8*)reference + nameOffset + 0x18);
    s32 shadersOffset = file->mShadersOffset;
    if (nameOffset == 0) shaderName = (const char*)v;
    s32 shaderDictionary = (s32)(shadersOffset == 0 ? (u8*)(void*)v : (u8*)file + shadersOffset + 0x40);
    const char* searchedName = (const char*)shaderDictionary;
    s32 v3 = 0;
    if ((u32)(s32)searchedName != (u32)v3) {
        searchedName = shaderName;
        v3 = 0;
    }
    s32 isResolved = v;
    field<s32>(&foundResult, 0x4) = shaderDictionary;
    if ((u32)(s32)searchedName != (u32)v3) {
        nw::ut::ResDictionaryNode* shaderNode = nw::ut::findDictionaryNode((nw::ut::ResDictionary**)&foundResult.mIsResolved, shaderName, strlen(shaderName));
        if (shaderNode) {
            s32 shaderOffset = field<s32>(shaderNode, 0xC);
            shader = (s32)(shaderOffset == 0 ? (u8*)(void*)v : (u8*)shaderNode + shaderOffset + 0xC);
            goto L24;
        }
    }
    shader = 0;
L24:;
    s32 v9 = shader;
    if (v9 != 0) {
        nw::gfx::ResReferenceShader* nextReference = ((s32)0x80000001 & ~field<s32>(shader, 0x0)) != 0 ? (nw::gfx::ResReferenceShader*)v : (nw::gfx::ResReferenceShader*)shader;
        if (!nextReference) {
            reference->mTargetOffset = shader - (s32)&reference->mTargetOffset;
        } else {
            heldResult.mTarget = (void*)v;
            heldResult.mIsResolved = v;
            nw::gfx::resolveShaderReferenceInFile(&foundResult, nextReference, file);
            heldResult.assign(&foundResult);
            if (!heldResult.mIsResolved) goto L40;
            void* target = heldResult.mTarget;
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

s32 nw::gfx::setupFragmentLightingTable(nw::gfx::ResFragmentLightingTable** table, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResLookupTable* fresnelHandle;
    nw::gfx::ResLookupTable* reflectanceBHandle;
    nw::gfx::ResLookupTable* reflectanceGHandle;
    nw::gfx::ResLookupTable* reflectanceRHandle;
    nw::gfx::ResLookupTable* distribution1Handle;
    nw::gfx::ResLookupTable* distribution0Handle;
    s32 v = 0;
    s32 result = v;
    nw::gfx::ResFragmentLightingTable* table2 = *table;
    s32 distribution0Offset = table2->mDistribution0Offset;
    s32 distribution0 = (s32)(distribution0Offset == 0 ? (u8*)(void*)v : (u8*)table2 + distribution0Offset + 0xC);
    if (distribution0 != 0) {
        nw::gfx::ResFragmentLightingTable* table3 = *table;
        s32 distribution0Offset2 = table3->mDistribution0Offset;
        s32 distribution0Sampler = (s32)(distribution0Offset2 == 0 ? (u8*)(void*)v : (u8*)table3 + distribution0Offset2 + 0xC);
        s32 distribution0ReferenceOffset = field<s32>(distribution0Sampler, 0x8);
        nw::gfx::ResReferenceLookupTable* distribution0Reference = distribution0ReferenceOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)v : (nw::gfx::ResReferenceLookupTable*)(distribution0Sampler + distribution0ReferenceOffset + 8);
        if (!distribution0Reference || (s32)(distribution0Reference->mTypeInfo & 0x40000000) == 0) distribution0Reference = (nw::gfx::ResReferenceLookupTable*)v;
        s32 distribution0Result = nw::gfx::setupLookupTableReference(distribution0Reference, file);
        if ((distribution0Result >> 0x1F) + 1 != 0) {
            nw::gfx::ResFragmentLightingTable* table4 = *table;
            s32 distribution0Offset3 = table4->mDistribution0Offset;
            s32 foundDistribution0Sampler = (s32)(distribution0Offset3 == 0 ? (u8*)(void*)v : (u8*)table4 + distribution0Offset3 + 0xC);
            s32 distribution0TableOffset = field<s32>(foundDistribution0Sampler, 0x8);
            distribution0Handle = distribution0TableOffset == 0 ? (nw::gfx::ResLookupTable*)v : (nw::gfx::ResLookupTable*)(distribution0TableOffset + foundDistribution0Sampler + 8);
            result |= nw::gfx::setupLookupTable(&distribution0Handle);
        }
        result |= distribution0Result;
    }
    nw::gfx::ResFragmentLightingTable* table5 = *table;
    s32 distribution1Offset = table5->mDistribution1Offset;
    s32 distribution1 = (s32)(distribution1Offset == 0 ? (u8*)(void*)v : (u8*)table5 + distribution1Offset + 0x10);
    if (distribution1 != 0) {
        nw::gfx::ResFragmentLightingTable* table6 = *table;
        s32 distribution1Offset2 = table6->mDistribution1Offset;
        s32 distribution1Sampler = (s32)(distribution1Offset2 == 0 ? (u8*)(void*)v : (u8*)table6 + distribution1Offset2 + 0x10);
        s32 distribution1ReferenceOffset = field<s32>(distribution1Sampler, 0x8);
        nw::gfx::ResReferenceLookupTable* distribution1Reference = distribution1ReferenceOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)v : (nw::gfx::ResReferenceLookupTable*)(distribution1Sampler + distribution1ReferenceOffset + 8);
        if (!distribution1Reference || (s32)(distribution1Reference->mTypeInfo & 0x40000000) == 0) distribution1Reference = (nw::gfx::ResReferenceLookupTable*)v;
        s32 distribution1Result = nw::gfx::setupLookupTableReference(distribution1Reference, file);
        if ((distribution1Result >> 0x1F) + 1 != 0) {
            nw::gfx::ResFragmentLightingTable* table7 = *table;
            s32 distribution1Offset3 = table7->mDistribution1Offset;
            s32 foundDistribution1Sampler = (s32)(distribution1Offset3 == 0 ? (u8*)(void*)v : (u8*)table7 + distribution1Offset3 + 0x10);
            s32 distribution1TableOffset = field<s32>(foundDistribution1Sampler, 0x8);
            distribution1Handle = distribution1TableOffset == 0 ? (nw::gfx::ResLookupTable*)v : (nw::gfx::ResLookupTable*)(distribution1TableOffset + foundDistribution1Sampler + 8);
            result |= nw::gfx::setupLookupTable(&distribution1Handle);
        }
        result |= distribution1Result;
    }
    nw::gfx::ResFragmentLightingTable* table8 = *table;
    s32 reflectanceROffset = table8->mReflectanceROffset;
    s32 reflectanceR = (s32)(reflectanceROffset == 0 ? (u8*)(void*)v : (u8*)table8 + reflectanceROffset);
    if (reflectanceR != 0) {
        nw::gfx::ResFragmentLightingTable* table9 = *table;
        s32 reflectanceROffset2 = table9->mReflectanceROffset;
        s32 reflectanceRSampler = (s32)(reflectanceROffset2 == 0 ? (u8*)(void*)v : (u8*)table9 + reflectanceROffset2);
        s32 reflectanceRReferenceOffset = field<s32>(reflectanceRSampler, 0x8);
        nw::gfx::ResReferenceLookupTable* reflectanceRReference = reflectanceRReferenceOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)v : (nw::gfx::ResReferenceLookupTable*)(reflectanceRSampler + reflectanceRReferenceOffset + 8);
        if (!reflectanceRReference || (s32)(reflectanceRReference->mTypeInfo & 0x40000000) == 0) reflectanceRReference = (nw::gfx::ResReferenceLookupTable*)v;
        s32 reflectanceRResult = nw::gfx::setupLookupTableReference(reflectanceRReference, file);
        if ((reflectanceRResult >> 0x1F) + 1 != 0) {
            nw::gfx::ResFragmentLightingTable* table10 = *table;
            s32 reflectanceROffset3 = table10->mReflectanceROffset;
            s32 foundReflectanceRSampler = (s32)(reflectanceROffset3 == 0 ? (u8*)(void*)v : (u8*)table10 + reflectanceROffset3);
            s32 reflectanceRTableOffset = field<s32>(foundReflectanceRSampler, 0x8);
            reflectanceRHandle = reflectanceRTableOffset == 0 ? (nw::gfx::ResLookupTable*)v : (nw::gfx::ResLookupTable*)(reflectanceRTableOffset + foundReflectanceRSampler + 8);
            result |= nw::gfx::setupLookupTable(&reflectanceRHandle);
        }
        result |= reflectanceRResult;
    }
    nw::gfx::ResFragmentLightingTable* table11 = *table;
    s32 reflectanceGOffset = table11->mReflectanceGOffset;
    s32 reflectanceG = (s32)(reflectanceGOffset == 0 ? (u8*)(void*)v : (u8*)table11 + reflectanceGOffset + 0x4);
    if (reflectanceG != 0) {
        nw::gfx::ResFragmentLightingTable* table12 = *table;
        s32 reflectanceGOffset2 = table12->mReflectanceGOffset;
        s32 reflectanceGSampler = (s32)(reflectanceGOffset2 == 0 ? (u8*)(void*)v : (u8*)table12 + reflectanceGOffset2 + 0x4);
        s32 reflectanceGReferenceOffset = field<s32>(reflectanceGSampler, 0x8);
        nw::gfx::ResReferenceLookupTable* reflectanceGReference = reflectanceGReferenceOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)v : (nw::gfx::ResReferenceLookupTable*)(reflectanceGSampler + reflectanceGReferenceOffset + 8);
        if (!reflectanceGReference || (s32)(reflectanceGReference->mTypeInfo & 0x40000000) == 0) reflectanceGReference = (nw::gfx::ResReferenceLookupTable*)v;
        s32 reflectanceGResult = nw::gfx::setupLookupTableReference(reflectanceGReference, file);
        if ((reflectanceGResult >> 0x1F) + 1 != 0) {
            nw::gfx::ResFragmentLightingTable* table13 = *table;
            s32 reflectanceGOffset3 = table13->mReflectanceGOffset;
            s32 foundReflectanceGSampler = (s32)(reflectanceGOffset3 == 0 ? (u8*)(void*)v : (u8*)table13 + reflectanceGOffset3 + 0x4);
            s32 reflectanceGTableOffset = field<s32>(foundReflectanceGSampler, 0x8);
            reflectanceGHandle = reflectanceGTableOffset == 0 ? (nw::gfx::ResLookupTable*)v : (nw::gfx::ResLookupTable*)(reflectanceGTableOffset + foundReflectanceGSampler + 8);
            result |= nw::gfx::setupLookupTable(&reflectanceGHandle);
        }
        result |= reflectanceGResult;
    }
    nw::gfx::ResFragmentLightingTable* table14 = *table;
    s32 reflectanceBOffset = table14->mReflectanceBOffset;
    s32 reflectanceB = (s32)(reflectanceBOffset == 0 ? (u8*)(void*)v : (u8*)table14 + reflectanceBOffset + 0x8);
    if (reflectanceB != 0) {
        nw::gfx::ResFragmentLightingTable* table15 = *table;
        s32 reflectanceBOffset2 = table15->mReflectanceBOffset;
        s32 reflectanceBSampler = (s32)(reflectanceBOffset2 == 0 ? (u8*)(void*)v : (u8*)table15 + reflectanceBOffset2 + 0x8);
        s32 reflectanceBReferenceOffset = field<s32>(reflectanceBSampler, 0x8);
        nw::gfx::ResReferenceLookupTable* reflectanceBReference = reflectanceBReferenceOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)v : (nw::gfx::ResReferenceLookupTable*)(reflectanceBSampler + reflectanceBReferenceOffset + 8);
        if (!reflectanceBReference || (s32)(reflectanceBReference->mTypeInfo & 0x40000000) == 0) reflectanceBReference = (nw::gfx::ResReferenceLookupTable*)v;
        s32 reflectanceBResult = nw::gfx::setupLookupTableReference(reflectanceBReference, file);
        if ((reflectanceBResult >> 0x1F) + 1 != 0) {
            nw::gfx::ResFragmentLightingTable* table16 = *table;
            s32 reflectanceBOffset3 = table16->mReflectanceBOffset;
            s32 foundReflectanceBSampler = (s32)(reflectanceBOffset3 == 0 ? (u8*)(void*)v : (u8*)table16 + reflectanceBOffset3 + 0x8);
            s32 reflectanceBTableOffset = field<s32>(foundReflectanceBSampler, 0x8);
            reflectanceBHandle = reflectanceBTableOffset == 0 ? (nw::gfx::ResLookupTable*)v : (nw::gfx::ResLookupTable*)(reflectanceBTableOffset + foundReflectanceBSampler + 8);
            result |= nw::gfx::setupLookupTable(&reflectanceBHandle);
        }
        result |= reflectanceBResult;
    }
    nw::gfx::ResFragmentLightingTable* table17 = *table;
    s32 fresnelOffset = table17->mFresnelOffset;
    s32 fresnel = (s32)(fresnelOffset == 0 ? (u8*)(void*)v : (u8*)table17 + fresnelOffset + 0x14);
    if (fresnel != 0) {
        nw::gfx::ResFragmentLightingTable* table18 = *table;
        s32 fresnelOffset2 = table18->mFresnelOffset;
        s32 fresnelSampler = (s32)(fresnelOffset2 == 0 ? (u8*)(void*)v : (u8*)table18 + fresnelOffset2 + 0x14);
        s32 fresnelReferenceOffset = field<s32>(fresnelSampler, 0x8);
        nw::gfx::ResReferenceLookupTable* fresnelReference = fresnelReferenceOffset == 0 ? (nw::gfx::ResReferenceLookupTable*)v : (nw::gfx::ResReferenceLookupTable*)(fresnelSampler + fresnelReferenceOffset + 8);
        if (!fresnelReference || (s32)(fresnelReference->mTypeInfo & 0x40000000) == 0) fresnelReference = (nw::gfx::ResReferenceLookupTable*)v;
        s32 fresnelResult = nw::gfx::setupLookupTableReference(fresnelReference, file);
        if ((fresnelResult >> 0x1F) + 1 != 0) {
            nw::gfx::ResFragmentLightingTable* table19 = *table;
            s32 fresnelOffset3 = table19->mFresnelOffset;
            s32 foundFresnelSampler = (s32)(fresnelOffset3 == 0 ? (u8*)(void*)v : (u8*)table19 + fresnelOffset3 + 0x14);
            s32 fresnelTableOffset = field<s32>(foundFresnelSampler, 0x8);
            if (fresnelTableOffset != 0) v = fresnelTableOffset + foundFresnelSampler + 8;
            fresnelHandle = (nw::gfx::ResLookupTable*)v;
            result |= nw::gfx::setupLookupTable(&fresnelHandle);
        }
        result |= fresnelResult;
    }
    return result;
}

void nw::gfx::cleanupFragmentLightingTable(nw::gfx::ResFragmentLightingTable** table)
{
    nw::gfx::ResLookupTable* fresnelHandle;
    nw::gfx::ResLookupTable* distribution1Handle;
    nw::gfx::ResLookupTable* distribution0Handle;
    nw::gfx::ResLookupTable* reflectanceBHandle;
    nw::gfx::ResLookupTable* reflectanceGHandle;
    nw::gfx::ResLookupTable* reflectanceRHandle;
    nw::gfx::ResFragmentLightingTable* table2 = *table;
    s32 v = 0;
    s32 reflectanceROffset = table2->mReflectanceROffset;
    s32 reflectanceRSampler = (s32)(reflectanceROffset == 0 ? (u8*)(void*)v : (u8*)table2 + reflectanceROffset);
    if (reflectanceRSampler != 0) {
        s32 reflectanceRTableOffset = field<s32>(reflectanceRSampler, 0x8);
        s32 reflectanceRTable = reflectanceRTableOffset == 0 ? v : reflectanceRSampler + reflectanceRTableOffset + 8;
        reflectanceRHandle = (nw::gfx::ResLookupTable*)reflectanceRTable;
        if (reflectanceRTable != 0) nw::gfx::cleanupLookupTable(&reflectanceRHandle);
    }
    nw::gfx::ResFragmentLightingTable* table3 = *table;
    s32 reflectanceGOffset = table3->mReflectanceGOffset;
    s32 reflectanceGSampler = (s32)(reflectanceGOffset == 0 ? (u8*)(void*)v : (u8*)table3 + reflectanceGOffset + 0x4);
    if (reflectanceGSampler != 0) {
        s32 reflectanceGTableOffset = field<s32>(reflectanceGSampler, 0x8);
        s32 reflectanceGTable = reflectanceGTableOffset == 0 ? v : reflectanceGSampler + reflectanceGTableOffset + 8;
        reflectanceGHandle = (nw::gfx::ResLookupTable*)reflectanceGTable;
        if (reflectanceGTable != 0) nw::gfx::cleanupLookupTable(&reflectanceGHandle);
    }
    nw::gfx::ResFragmentLightingTable* table4 = *table;
    s32 reflectanceBOffset = table4->mReflectanceBOffset;
    s32 reflectanceBSampler = (s32)(reflectanceBOffset == 0 ? (u8*)(void*)v : (u8*)table4 + reflectanceBOffset + 0x8);
    if (reflectanceBSampler != 0) {
        s32 reflectanceBTableOffset = field<s32>(reflectanceBSampler, 0x8);
        s32 reflectanceBTable = reflectanceBTableOffset == 0 ? v : reflectanceBSampler + reflectanceBTableOffset + 8;
        reflectanceBHandle = (nw::gfx::ResLookupTable*)reflectanceBTable;
        if (reflectanceBTable != 0) nw::gfx::cleanupLookupTable(&reflectanceBHandle);
    }
    nw::gfx::ResFragmentLightingTable* table5 = *table;
    s32 distribution0Offset = table5->mDistribution0Offset;
    s32 distribution0Sampler = (s32)(distribution0Offset == 0 ? (u8*)(void*)v : (u8*)table5 + distribution0Offset + 0xC);
    if (distribution0Sampler != 0) {
        s32 distribution0TableOffset = field<s32>(distribution0Sampler, 0x8);
        s32 distribution0Table = distribution0TableOffset == 0 ? v : distribution0Sampler + distribution0TableOffset + 8;
        distribution0Handle = (nw::gfx::ResLookupTable*)distribution0Table;
        if (distribution0Table != 0) nw::gfx::cleanupLookupTable(&distribution0Handle);
    }
    nw::gfx::ResFragmentLightingTable* table6 = *table;
    s32 distribution1Offset = table6->mDistribution1Offset;
    s32 distribution1Sampler = (s32)(distribution1Offset == 0 ? (u8*)(void*)v : (u8*)table6 + distribution1Offset + 0x10);
    if (distribution1Sampler != 0) {
        s32 distribution1TableOffset = field<s32>(distribution1Sampler, 0x8);
        s32 distribution1Table = distribution1TableOffset == 0 ? v : distribution1Sampler + distribution1TableOffset + 8;
        distribution1Handle = (nw::gfx::ResLookupTable*)distribution1Table;
        if (distribution1Table != 0) nw::gfx::cleanupLookupTable(&distribution1Handle);
    }
    nw::gfx::ResFragmentLightingTable* table7 = *table;
    s32 fresnelOffset = table7->mFresnelOffset;
    s32 fresnelSampler = (s32)(fresnelOffset == 0 ? (u8*)(void*)v : (u8*)table7 + fresnelOffset + 0x14);
    if (fresnelSampler != 0) {
        s32 fresnelTableOffset = field<s32>(fresnelSampler, 0x8);
        fresnelSampler += 8;
        if (fresnelTableOffset != 0) v = fresnelTableOffset + fresnelSampler;
        fresnelHandle = (nw::gfx::ResLookupTable*)v;
        if (v != 0) nw::gfx::cleanupLookupTable(&fresnelHandle);
    }
}
