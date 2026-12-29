#include "Library/Nw/FragmentShaderSetup.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ShaderReference.hpp"
#include "Library/Nw/TextureMapperTexture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 sLayerConfigReflectanceTables[8];
extern void* sSetupPixelBasedTextureMapperFunc;
extern void* sSetupProceduralTextureMapperFunc;
extern void* sCleanupPixelBasedTextureMapperFunc;
extern void* sCleanupProceduralTextureMapperFunc;

s32 nw::gfx::setupTextureMapper(nw::gfx::ResTextureMapper** textureMapper, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResTextureMapper* textureMapper2 = *textureMapper;
    s32 result = 0;
    u32 typeInfo = textureMapper2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000000) {
        result |= ((s32 (*)(s32, s32, s32))sSetupPixelBasedTextureMapperFunc)((s32)textureMapper2, (s32)allocator, (s32)file);
    } else if ((s32)typeInfo == 0x40000000) {
        result |= ((s32 (*)(s32, s32, s32))sSetupProceduralTextureMapperFunc)((s32)textureMapper2, (s32)allocator, (s32)file);
    }
    return result;
}

void nw::gfx::cleanupTextureMapper(nw::gfx::ResTextureMapper** textureMapper)
{
    nw::gfx::ResTextureMapper* textureMapper2 = *textureMapper;
    u32 typeInfo = textureMapper2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000000) {
        ((void (*)(s32))sCleanupPixelBasedTextureMapperFunc)((s32)textureMapper2);
        return;
    }
    if ((s32)typeInfo != 0x40000000) return;
    ((void (*)(s32))sCleanupProceduralTextureMapperFunc)((s32)textureMapper2);
}

bool nw::gfx::disableLayersWithoutTables(nw::gfx::ResFragmentShader** fragmentShader)
{
    s32 isReflectanceMissing;
    s32 reflectanceGOffset;
    s32 reflectanceG;
    s32 v46;
    s32 reflectanceBOffset;
    s32 reflectanceB;
    s32 reflectanceBSampler;
    s32 reflectanceBTableOffset;
    s32 distribution1Flag;
    s32 distribution1Offset;
    s32 distribution1;
    s32 v22;
    s32 v27;
    s32 v28;
    s32 fresnelOffset;
    s32 fresnel;
    s32 v30;
    s32 reflectanceFlag;
    s32 v9;
    s32 v10;
    u8 reflectanceTables;
    s32 v34;
    s32 v35;
    s32 v = 0;
    nw::gfx::ResFragmentShader* fragmentShader2 = *fragmentShader;
    s32 isComplete = 1;
    s32 lightingTableOffset = fragmentShader2->mLightingTableOffset;
    s32* lightingTable = &fragmentShader2->mLightingTableOffset;
    if (lightingTableOffset != 0) lightingTable = (s32*)((u8*)lightingTable + lightingTableOffset);
    u32 flags = fragmentShader2->mFlags;
    if (lightingTableOffset == 0) lightingTable = (s32*)v;
    s32 v3 = 2 & ~flags;
    if (v3 != 0) {
        distribution1Flag = 4;
        s32 v5 = (((u32)lightingTableOffset >= 0) != 0);
        s32 v6 = distribution1Flag & ~flags;
        if (v6 != 0) {
            s32 v7 = (u8)fragmentShader2->mFresnelConfig;
            if (v7 != 0) goto L40;
            reflectanceFlag = 32;
            v9 = ((v5 != 0) != 0);
            v10 = reflectanceFlag & ~flags;
            if (v10 != 0) goto L9B;
            goto L56;
        }
    } else {
        s32 distribution0Offset = lightingTable[3];
        s32 distribution0 = (s32)(distribution0Offset == 0 ? (u8*)(void*)v : (u8*)lightingTable + distribution0Offset + 0xC);
        s32 v12 = 0;
        if (distribution0 != v12) {
            s32 distribution0Sampler = (s32)(distribution0Offset == 0 ? (u8*)(void*)v : (u8*)lightingTable + distribution0Offset + 0xC);
            s32 distribution0TableOffset = field<s32>(distribution0Sampler, 0x8);
            distribution0 = distribution0TableOffset == 0 ? v : distribution0Sampler + distribution0TableOffset + 8;
            v12 = 0;
            if (distribution0 != v12) {
                distribution1Flag = 4;
                s32 v15 = ((u32)distribution0 >= (u32)v12);
                s32 v16 = distribution1Flag & ~flags;
                if (v16 == 0) goto L28;
                s32 v17 = (u8)fragmentShader2->mFresnelConfig;
                if (v17 != 0) goto L40;
                reflectanceFlag = 32;
                v9 = ((v15 != 0) != 0);
                v10 = reflectanceFlag & ~flags;
                if (v10 != 0) goto L9B;
                goto L56;
            }
        }
        flags &= ~((u8)2);
        isComplete = 0;
        distribution1Flag = 4;
        s32 v18 = ((u32)distribution0 >= (u32)v12);
        s32 v19 = distribution1Flag & ~flags;
        if (v19 != 0) {
            s32 v20 = (u8)fragmentShader2->mFresnelConfig;
            if (v20 != 0) goto L40;
            reflectanceFlag = 32;
            v9 = ((v18 != 0) != 0);
            v10 = reflectanceFlag & ~flags;
            if (v10 != 0) goto L9B;
            goto L56;
        }
    }
L28:;
    distribution1Offset = lightingTable[4];
    distribution1 = (s32)(distribution1Offset == 0 ? (u8*)(void*)v : (u8*)lightingTable + distribution1Offset + 0x10);
    v22 = 0;
    if (distribution1 != v22) {
        s32 distribution1Sampler = (s32)(distribution1Offset == 0 ? (u8*)(void*)v : (u8*)lightingTable + distribution1Offset + 0x10);
        s32 distribution1TableOffset = field<s32>(distribution1Sampler, 0x8);
        distribution1 = distribution1TableOffset == 0 ? v : distribution1Sampler + distribution1TableOffset + 8;
        v22 = 0;
        if (distribution1 != v22) {
            s32 v25 = (u8)fragmentShader2->mFresnelConfig;
            s32 v26 = ((u32)distribution1 >= (u32)v22);
            if (v25 != 0) goto L40;
            reflectanceFlag = 32;
            v9 = (v26 != 0);
            v10 = reflectanceFlag & ~flags;
            if (v10 != 0) goto L9B;
            goto L56;
        }
    }
    flags &= ~((u8)distribution1Flag);
    isComplete = 0;
    v27 = (u8)fragmentShader2->mFresnelConfig;
    v28 = ((u32)distribution1 >= (u32)v22);
    if (v27 == 0) {
        reflectanceFlag = 32;
        v9 = (v28 != 0);
        v10 = reflectanceFlag & ~flags;
        if (v10 != 0) goto L9B;
        goto L56;
    }
L40:;
    fresnelOffset = lightingTable[5];
    fresnel = (s32)(fresnelOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + fresnelOffset + 0x14);
    v30 = 0;
    if (fresnel != v30) {
        s32 fresnelSampler = (s32)(fresnelOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + fresnelOffset + 0x14);
        s32 fresnelTableOffset = field<s32>(fresnelSampler, 0x8);
        fresnel = fresnelTableOffset == 0 ? v : fresnelSampler + fresnelTableOffset + 8;
        v30 = 0;
        if (fresnel != v30) {
            reflectanceFlag = 32;
            v9 = ((u32)fresnel >= (u32)v30);
            v10 = reflectanceFlag & ~flags;
            if (v10 != 0) goto L9B;
            goto L56;
        }
    }
    isComplete = 0;
    fragmentShader2->mFresnelConfig = v;
    reflectanceFlag = 32;
    v9 = ((u32)fresnel >= (u32)v30);
    v10 = reflectanceFlag & ~flags;
    if (v10 != 0) goto L9B;
L56:;
    isReflectanceMissing = 0;
    reflectanceTables = sLayerConfigReflectanceTables[(u8)fragmentShader2->mLayerConfig];
    v34 = (v9 != 0);
    v35 = 1 & ~reflectanceTables;
    if (v35 != 0) {
        s32 v36 = 2 & ~reflectanceTables;
        if (v36 != 0) {
            if ((distribution1Flag & ~reflectanceTables) != 0) goto L95;
            goto L85;
        }
    } else {
        s32 reflectanceROffset = *lightingTable;
        s32 reflectanceR = (s32)(reflectanceROffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + reflectanceROffset);
        s32 v38 = 0;
        if (reflectanceR != v38) {
            s32 reflectanceRSamplerOffset = *lightingTable;
            s32 reflectanceRSampler = (s32)(reflectanceRSamplerOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + reflectanceRSamplerOffset);
            s32 reflectanceRTableOffset = field<s32>(reflectanceRSampler, 0x8);
            reflectanceR = reflectanceRTableOffset == 0 ? v : reflectanceRSampler + reflectanceRTableOffset + 8;
            v38 = 0;
            if (reflectanceR != v38) {
                s32 v41 = ((u32)reflectanceR >= (u32)v38);
                s32 v42 = 2 & ~reflectanceTables;
                if (v42 == 0) goto L71;
                if ((distribution1Flag & ~reflectanceTables) != 0) goto L95;
                goto L85;
            }
        }
        isReflectanceMissing = 1;
        s32 v43 = ((u32)reflectanceR >= (u32)v38);
        s32 v44 = 2 & ~reflectanceTables;
        if (v44 != 0) {
            if ((distribution1Flag & ~reflectanceTables) != 0) goto L95;
            goto L85;
        }
    }
L71:;
    reflectanceGOffset = lightingTable[1];
    reflectanceG = (s32)(reflectanceGOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + reflectanceGOffset + 0x4);
    v46 = 0;
    if (reflectanceG != v46) {
        s32 reflectanceGSampler = (s32)(reflectanceGOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + reflectanceGOffset + 0x4);
        s32 reflectanceGTableOffset = field<s32>(reflectanceGSampler, 0x8);
        reflectanceG = reflectanceGTableOffset == 0 ? v : reflectanceGSampler + reflectanceGTableOffset + 8;
        v46 = 0;
        if (reflectanceG != v46) {
            if ((distribution1Flag & ~reflectanceTables) != 0) goto L95;
            goto L85;
        }
    }
    isReflectanceMissing = 1;
    if ((distribution1Flag & ~reflectanceTables) != 0) goto L95;
L85:;
    reflectanceBOffset = lightingTable[2];
    reflectanceB = (s32)(reflectanceBOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + reflectanceBOffset + 0x8);
    if (reflectanceB == 0) goto L97;
    reflectanceBSampler = (s32)(reflectanceBOffset == 0 ? (u8*)(void*)v : (u8*)lightingTable + reflectanceBOffset + 0x8);
    reflectanceBTableOffset = field<s32>(reflectanceBSampler, 0x8);
    if (reflectanceBTableOffset != 0) v = reflectanceBTableOffset + reflectanceBSampler + 8;
    if (v == 0) goto L97;
L95:;
    if (isReflectanceMissing == 0) goto L9B;
L97:;
    flags &= ~((u8)reflectanceFlag);
    isComplete = 0;
L9B:;
    fragmentShader2->mFlags = flags;
    return isComplete;
}

s32 nw::gfx::setupFragmentShader(nw::gfx::ResFragmentShader** fragmentShader, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResFragmentLightingTable* lightingTableHandle;
    nw::gfx::ResFragmentShader* fragmentShader2 = *fragmentShader;
    s32 v = 0;
    s32 v2 = v;
    s32 lightingTableOffset = fragmentShader2->mLightingTableOffset;
    if (lightingTableOffset != 0) v = (s32)((u8*)fragmentShader2 + lightingTableOffset + 0x28);
    lightingTableHandle = (nw::gfx::ResFragmentLightingTable*)v;
    s32 result = v2 | nw::gfx::setupFragmentLightingTable(&lightingTableHandle, allocator, file);
    if (!nw::gfx::disableLayersWithoutTables(fragmentShader)) result |= 8;
    return result;
}

void nw::gfx::cleanupFragmentShader(nw::gfx::ResFragmentShader** fragmentShader)
{
    nw::gfx::ResFragmentLightingTable* lightingTableHandle;
    nw::gfx::ResFragmentShader* fragmentShader2 = *fragmentShader;
    s32 lightingTableOffset = fragmentShader2->mLightingTableOffset;
    s32 lightingTable = (s32)(lightingTableOffset == 0 ? NULL : (u8*)fragmentShader2 + lightingTableOffset + 0x28);
    lightingTableHandle = (nw::gfx::ResFragmentLightingTable*)lightingTable;
    if (lightingTable != 0) nw::gfx::cleanupFragmentLightingTable(&lightingTableHandle);
}
