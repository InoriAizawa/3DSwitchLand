#include "Library/Nw/MaterialSetup.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FragmentShaderSetup.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Library/Nw/ShaderReference.hpp"
#include "Library/Nw/ShadowTexture.hpp"
#include "Library/Nw/TextureMapperTexture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern void* sSetupImageTextureFunc;
extern void* sSetupCubeTextureFunc;
extern void* sSetupReferenceTextureFunc;
extern void* sSetupProceduralTextureFunc;
extern void* sSetupShadowTextureFunc;

s32 nw::gfx::setupTexture(nw::gfx::ResTexture** texture)
{
    void* sSetupCubeTextureFunc2;
    nw::gfx::ResTexture* texture2 = *texture;
    u32 typeInfo = texture2->mTypeInfo;
    if ((s32)typeInfo == 0x20000009) {
        sSetupCubeTextureFunc2 = sSetupCubeTextureFunc;
    } else if ((s32)typeInfo > 0x20000009) {
        if ((s32)((s32)typeInfo - 16) == 0x20000001) {
            ((void (*)(s32))sSetupImageTextureFunc)((s32)texture2);
            return 0;
        }
        if ((s32)(typeInfo + (s32)(s32)0xDFFFFFEF) != 16) return 0;
        sSetupCubeTextureFunc2 = sSetupShadowTextureFunc;
    } else if ((s32)typeInfo == 0x20000002) {
        sSetupCubeTextureFunc2 = sSetupProceduralTextureFunc;
    } else {
        if ((s32)typeInfo != 0x20000004) return 0;
        sSetupCubeTextureFunc2 = sSetupReferenceTextureFunc;
    }
    ((void (*)(s32))sSetupCubeTextureFunc2)((s32)texture2);
    return 0;
}

s32 nw::gfx::setupMaterialShader(nw::gfx::ResMaterial* material, nw::os::IAllocator* allocator, nw::gfx::ResShader* shader, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult heldResult;
    nw::gfx::ResolveReferenceResult foundResult;
    nw::gfx::ResShader* resolvedShader;
    nw::gfx::ResShader* shaderHandle;
    s32 isShaderReady;
    shaderHandle = shader;
    s32 shaderResource = (s32)shaderHandle;
    s32 result = 0;
    s32 v2 = shaderResource;
    if (v2 != 0) {
        s32 v3 = shaderResource;
        s32 v4 = (s32)0x80000001 & ~field<s32>(shaderResource, 0x0);
        if (v4 != 0) v3 = 0;
        nw::gfx::ResReferenceShader* resReferenceShader = (nw::gfx::ResReferenceShader*)v3;
        if (resReferenceShader) {
            s32 targetOffset = resReferenceShader->mTargetOffset;
            s32 target = (s32)(targetOffset == 0 ? NULL : (u8*)resReferenceShader + targetOffset + 0x1C);
            if (target == 0) {
                heldResult.mTarget = NULL;
                heldResult.mIsResolved = false;
                nw::gfx::resolveShaderReferenceInFile(&foundResult, resReferenceShader, file);
                heldResult.assign(&foundResult);
                if (!heldResult.mIsResolved) {
                    result |= (s32)0x80000002;
                    goto L32;
                }
                resolvedShader = (nw::gfx::ResShader*)heldResult.mTarget;
                goto L2D;
            }
            shaderResource = (s32)(targetOffset == 0 ? NULL : (u8*)resReferenceShader + targetOffset + 0x1C);
        }
        resolvedShader = (nw::gfx::ResShader*)shaderResource;
    L2D:;
        result |= nw::gfx::setupResolvedShader(&resolvedShader, allocator);
    L32:;
        if (shaderHandle && (result >> 0x1F) + 1 != 0) {
            isShaderReady = 1;
            goto L39;
        }
    }
    isShaderReady = 0;
L39:;
    if (isShaderReady != 0) {
        nw::gfx::ResMaterialData* data = material->mData;
        data->mFlags |= 128;
        nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference(&shaderHandle);
        s32 shaderProgramIndex = material->mData->mShaderProgramIndex;
        s32 programsOffset = resShader->mProgramsOffset;
        s32 programs = (s32)(programsOffset == 0 ? NULL : (u8*)resShader + programsOffset + 0x2C);
        s32 programOffset = field<s32>(programs, shaderProgramIndex * 4);
        s32 program = programOffset == 0 ? 0 : programOffset + (programs + (shaderProgramIndex << 2));
        s32* symbolsBegin = (s32*)field<s32>(program, 0x18);
        s32* symbolsOffset = symbolsBegin;
        if (symbolsOffset) symbolsBegin = (s32*)((u8*)symbolsBegin + program + 0x18);
        s32 symbolNum = field<s32>(program, 0x14);
        if (!symbolsOffset) symbolsBegin = NULL;
        nw::gfx::bindMaterialShaderParameters(material, symbolsBegin, &symbolsBegin[symbolNum]);
    }
    return result;
}

s32 nw::gfx::setupMaterialTextureMappers(nw::gfx::ResMaterial* material, nw::os::IAllocator* allocator, nw::gfx::ResMaterialData* data, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResTextureMapper* proceduralMapperHandle;
    nw::gfx::ResTextureMapper* mapperHandle;
    s32 methodCommand;
    s32 v = 0;
    s32 coordinateConfig = (u8)data->mTextureCoordinateConfig;
    s32 proceduralTextureMapperOffset = data->mProceduralTextureMapperOffset;
    s32 proceduralMapper = (s32)(proceduralTextureMapperOffset != 0 ? (u8*)data + proceduralTextureMapperOffset + 0x280 : NULL);
    s32 hasProceduralMapper = proceduralMapper == 0 ? proceduralMapper : 1;
    s32 coordinatorIndex = 0;
    do {
        s32 v5 = (s32)((u8*)data + coordinatorIndex * 4);
        s32 coordinatorMapperOffset = field<s32>(v5, 0x274);
        s32 hasMapper = coordinatorMapperOffset == 0 ? v : coordinatorMapperOffset + v5 + 0x274;
        nw::gfx::ResTextureCoordinator* resTextureCoordinator = &data->mTextureCoordinators[coordinatorIndex];
        if (hasMapper != 0) hasMapper = 1;
        s32 isEnabled = 0;
        if (coordinatorIndex == 0) {
            if (hasMapper == 0 && ((coordinateConfig != 0 && coordinateConfig != 1) || hasProceduralMapper == 0)) goto L5B;
        } else if (coordinatorIndex == 1) {
            if (hasMapper == 0) {
                if (coordinateConfig != 2) {
                    if (coordinateConfig != 1 && coordinateConfig != 3) {
                        if (coordinateConfig != 4 || hasProceduralMapper == 0) goto L5B;
                    } else {
                        s32 textureMapperOffsets = data->mTextureMapperOffsets[2];
                        s32 thirdMapper = (s32)(textureMapperOffsets == 0 ? (u8*)(void*)v : (u8*)data + textureMapperOffsets + 0x27C);
                        if (thirdMapper == 0) goto L5B;
                    }
                } else {
                    s32 textureMapperOffsets2 = data->mTextureMapperOffsets[2];
                    s32 hasThirdMapper = (s32)(textureMapperOffsets2 == 0 ? (u8*)(void*)v : (u8*)data + textureMapperOffsets2 + 0x27C);
                    s32 v11 = hasThirdMapper;
                    if (v11 != 0) hasThirdMapper = 1;
                    if ((hasThirdMapper | hasProceduralMapper) == 0) goto L5B;
                }
            }
        } else {
            if (coordinatorIndex != 2) goto L5B;
            if (coordinateConfig != 5) {
                if (coordinateConfig != 0 && coordinateConfig != 4) {
                    if (coordinateConfig != 3 || hasProceduralMapper == 0) goto L5B;
                } else if (hasMapper == 0) {
                    goto L5B;
                }
            } else if ((hasMapper | hasProceduralMapper) == 0) {
                goto L5B;
            }
        }
        isEnabled = 1;
    L5B:;
        coordinatorIndex++;
        resTextureCoordinator->mIsEnabled = isEnabled;
    } while (coordinatorIndex < 3);
    u32 textureSamplersHash = data->mTextureSamplersHash;
    s32 result = 0;
    for (s32 mapperIndex = 0; mapperIndex < 3; mapperIndex++) {
        s32 v13 = (s32)((u8*)data + mapperIndex * 4);
        s32 mapperOffset = field<s32>(v13, 0x274);
        s32 mapper = mapperOffset == 0 ? v : v13 + mapperOffset + 0x274;
        mapperHandle = (nw::gfx::ResTextureMapper*)mapper;
        if (mapper != 0) {
            s32 textureOffset = field<s32>(mapper, 0x8);
            s32 texture = textureOffset == 0 ? v : mapper + textureOffset + 8;
            if (texture != 0) {
                s32 mapperResult = nw::gfx::setupTextureMapper(&mapperHandle, allocator, file);
                s32 mapperResource = (s32)mapperHandle;
                s32 mapperStatus = mapperResult | result;
                result = mapperStatus;
                s32 command = field<s32>(mapperResource, 0x24) & ~0x70000000;
                field<s32>(mapperResource, 0x24) = command;
                if (mapperIndex == 0) {
                    switch ((u8)data->mTextureCoordinators[0].mMappingMethod) {
                    case 1:
                        methodCommand = command | 0x10000000;
                        break;
                    case 3:
                        methodCommand = command | 0x30000000;
                        break;
                    case 4:
                        methodCommand = command | 0x20000000;
                        break;
                    case 5:
                        methodCommand = command | 0x40000000;
                        break;
                    case 0: case 2: default:
                        goto L93;
                    }
                    field<s32>(mapperResource, 0x24) = methodCommand;
                }
            L93:;
                if ((mapperStatus >> 0x1F) + 1 != 0) {
                    if ((u8)data->mTextureCoordinators[0].mMappingMethod == 1) {
                        s32 cubeTextureOffset = field<s32>(mapperResource, 0x8);
                        s32 cubeTexture = cubeTextureOffset == 0 ? v : mapperResource + cubeTextureOffset + 8;
                        if (field<s32>(cubeTexture, 0x0) == 0x20000004) {
                            s32 cubeTargetOffset = field<s32>(cubeTexture, 0x1C);
                            cubeTexture = cubeTargetOffset == 0 ? v : cubeTexture + cubeTargetOffset + 0x1C;
                        }
                        if (field<s32>(cubeTexture, 0x0) != 0x20000009) result = mapperStatus | 32;
                    }
                    s32 hashedTextureOffset = field<s32>(mapperResource, 0x8);
                    s32 hashedTexture = hashedTextureOffset == 0 ? v : mapperResource + hashedTextureOffset + 8;
                    if (field<s32>(hashedTexture, 0x0) == 0x20000004) {
                        s32 hashedTargetOffset = field<s32>(hashedTexture, 0x1C);
                        hashedTexture = hashedTargetOffset == 0 ? v : hashedTexture + hashedTargetOffset + 0x1C;
                    }
                    if (mapperIndex != 0) hashedTexture = lsl(hashedTexture, mapperIndex << 3) | lsr(hashedTexture, (-mapperIndex << 3) + 32);
                    textureSamplersHash ^= hashedTexture;
                }
            }
        }
    }
    data->mTextureMappersHash = textureSamplersHash;
    s32 proceduralTextureMapperOffset2 = data->mProceduralTextureMapperOffset;
    s32 setUpProceduralMapper = (s32)(proceduralTextureMapperOffset2 == 0 ? (u8*)(void*)v : (u8*)data + proceduralTextureMapperOffset2 + 0x280);
    if (setUpProceduralMapper != 0) {
        if (proceduralTextureMapperOffset2 != 0) v = (s32)((u8*)data + proceduralTextureMapperOffset2 + 0x280);
        proceduralMapperHandle = (nw::gfx::ResTextureMapper*)v;
        result |= nw::gfx::setupTextureMapper(&proceduralMapperHandle, allocator, file);
    }
    s32 finalResult = result;
    if ((result >> 0x1F) + 1 != 0) {
        nw::gfx::ResMaterialData* data2 = material->mData;
        data2->mFlags |= 0x100;
    }
    return finalResult;
}

void nw::gfx::bindMaterialShaderParameters(nw::gfx::ResMaterial* material, s32* symbolsBegin, s32* symbolsEnd)
{
    for (s32 parameterIndex = 0; material->mData->mShaderParameterNum > parameterIndex; parameterIndex++) {
        nw::gfx::ResMaterialData* data = material->mData;
        s32 shaderParametersOffset = data->mShaderParametersOffset;
        s32 parameters = (s32)(shaderParametersOffset == 0 ? NULL : (u8*)data + shaderParametersOffset + 0x294);
        s32 parameterOffset = field<s32>(parameters, parameterIndex * 4);
        s32 parameter = parameterOffset == 0 ? 0 : parameterOffset + (parameters + (parameterIndex << 2));
        s32 isExist = parameter == 0 ? parameter : 1;
        if (isExist != 0) {
            s32 nameOffset = field<s32>(parameter, 0x0);
            const char* parameterName = nameOffset == 0 ? NULL : (const char*)(nameOffset + parameter);
            if (parameterName) {
                s32 symbolIndex = 0;
                if ((s32)((u32)(s32)((u8*)symbolsEnd + -(s32)symbolsBegin) >> 2) > symbolIndex) {
                    for (;;) {
                        s32* symbolEntry = &symbolsBegin[symbolIndex];
                        s32 symbolOffset = *symbolEntry;
                        s32 symbol = (s32)(symbolOffset == 0 ? NULL : (u8*)symbolEntry + symbolOffset);
                        const char* symbolName = (const char*)field<s32>(symbol, 0x0);
                        if (symbolName) symbolName = &symbolName[symbol];
                        s32 difference = strcmp(parameterName, symbolName);
                        if (difference == 0) break;
                        symbolIndex++;
                        if ((s32)((u32)(s32)((u8*)symbolsEnd + -(s32)symbolsBegin) >> 2) <= symbolIndex) goto L35;
                    }
                    field<s32>(parameter, 0x4) = symbolIndex;
                }
            }
        }
    L35:;
    }
}

void nw::gfx::updateFragmentLightingTableHash(nw::gfx::ResMaterial* material)
{
    nw::gfx::ResReferenceLookupTable* fresnelHandle;
    nw::gfx::ResReferenceLookupTable* reflectanceBHandle;
    nw::gfx::ResReferenceLookupTable* reflectanceGHandle;
    nw::gfx::ResReferenceLookupTable* reflectanceRHandle;
    nw::gfx::ResReferenceLookupTable* distribution1Handle;
    nw::gfx::ResReferenceLookupTable* distribution0Handle;
    s32 lightingTable;
    s32 v = 0;
    nw::gfx::ResMaterialData* data = material->mData;
    s32 fragmentShaderOffset = data->mFragmentShaderOffset;
    s32 fragmentShader = (s32)(fragmentShaderOffset == 0 ? (u8*)(void*)v : (u8*)data + fragmentShaderOffset + 0x288);
    s32 lightingTableOffset = field<s32>(fragmentShader, 0x28);
    if (lightingTableOffset != 0) lightingTable = lightingTableOffset + fragmentShader + 0x28;
    nw::gfx::ResMaterialData* data2 = material->mData;
    if (lightingTableOffset == 0) lightingTable = v;
    s32 distribution0Offset = field<s32>(lightingTable, 0xC);
    u32 hash = data2->mFragmentLightingTableParametersHash;
    s32 distribution0 = distribution0Offset == 0 ? v : lightingTable + distribution0Offset + 0xC;
    if (distribution0 != 0) {
        s32 distribution0Sampler = distribution0Offset == 0 ? v : lightingTable + distribution0Offset + 0xC;
        s32 distribution0TableOffset = field<s32>(distribution0Sampler, 0x8);
        s32 distribution0Table = distribution0TableOffset == 0 ? v : distribution0Sampler + distribution0TableOffset + 8;
        if (distribution0Table == 0 || (field<s32>(distribution0Table, 0x0) & 0x40000000) == 0) distribution0Table = v;
        distribution0Handle = (nw::gfx::ResReferenceLookupTable*)distribution0Table;
        if (distribution0Table != 0) hash ^= (s32)nw::gfx::dereferenceLookupTable(&distribution0Handle);
    }
    s32 distribution1Offset = field<s32>(lightingTable, 0x10);
    s32 distribution1 = distribution1Offset == 0 ? v : lightingTable + distribution1Offset + 16;
    if (distribution1 != 0) {
        s32 distribution1Sampler = distribution1Offset == 0 ? v : lightingTable + distribution1Offset + 16;
        s32 distribution1TableOffset = field<s32>(distribution1Sampler, 0x8);
        s32 distribution1Table = distribution1TableOffset == 0 ? v : distribution1Sampler + distribution1TableOffset + 8;
        if (distribution1Table == 0 || (field<s32>(distribution1Table, 0x0) & 0x40000000) == 0) distribution1Table = v;
        distribution1Handle = (nw::gfx::ResReferenceLookupTable*)distribution1Table;
        if (distribution1Table != 0) hash ^= ror((s32)nw::gfx::dereferenceLookupTable(&distribution1Handle), 0x1C);
    }
    s32 reflectanceROffset = field<s32>(lightingTable, 0x0);
    s32 v17 = lightingTable;
    s32 reflectanceR = reflectanceROffset == 0 ? v : reflectanceROffset + v17;
    if (reflectanceR != 0) {
        s32 reflectanceRSamplerOffset = field<s32>(v17, 0x0);
        s32 reflectanceRSampler = reflectanceRSamplerOffset == 0 ? v : v17 + reflectanceRSamplerOffset;
        s32 reflectanceRTableOffset = field<s32>(reflectanceRSampler, 0x8);
        s32 reflectanceRTable = reflectanceRTableOffset == 0 ? v : reflectanceRSampler + reflectanceRTableOffset + 8;
        if (reflectanceRTable == 0 || (field<s32>(reflectanceRTable, 0x0) & 0x40000000) == 0) reflectanceRTable = v;
        reflectanceRHandle = (nw::gfx::ResReferenceLookupTable*)reflectanceRTable;
        if (reflectanceRTable != 0) hash ^= ror((s32)nw::gfx::dereferenceLookupTable(&reflectanceRHandle), 0x18);
    }
    s32 reflectanceGOffset = field<s32>(lightingTable, 0x4);
    s32 reflectanceG = reflectanceGOffset == 0 ? v : lightingTable + reflectanceGOffset + 4;
    if (reflectanceG != 0) {
        s32 reflectanceGSampler = reflectanceGOffset == 0 ? v : lightingTable + reflectanceGOffset + 4;
        s32 reflectanceGTableOffset = field<s32>(reflectanceGSampler, 0x8);
        s32 reflectanceGTable = reflectanceGTableOffset == 0 ? v : reflectanceGSampler + reflectanceGTableOffset + 8;
        if (reflectanceGTable == 0 || (field<s32>(reflectanceGTable, 0x0) & 0x40000000) == 0) reflectanceGTable = v;
        reflectanceGHandle = (nw::gfx::ResReferenceLookupTable*)reflectanceGTable;
        if (reflectanceGTable != 0) hash ^= ror((s32)nw::gfx::dereferenceLookupTable(&reflectanceGHandle), 0x14);
    }
    s32 reflectanceBOffset = field<s32>(lightingTable, 0x8);
    s32 reflectanceB = reflectanceBOffset == 0 ? v : lightingTable + reflectanceBOffset + 8;
    if (reflectanceB != 0) {
        s32 reflectanceBSampler = reflectanceBOffset == 0 ? v : lightingTable + reflectanceBOffset + 8;
        s32 reflectanceBTableOffset = field<s32>(reflectanceBSampler, 0x8);
        s32 reflectanceBTable = reflectanceBTableOffset == 0 ? v : reflectanceBSampler + reflectanceBTableOffset + 8;
        if (reflectanceBTable == 0 || (field<s32>(reflectanceBTable, 0x0) & 0x40000000) == 0) reflectanceBTable = v;
        reflectanceBHandle = (nw::gfx::ResReferenceLookupTable*)reflectanceBTable;
        if (reflectanceBTable != 0) hash ^= ror((s32)nw::gfx::dereferenceLookupTable(&reflectanceBHandle), 16);
    }
    s32 fresnelOffset = field<s32>(lightingTable, 0x14);
    s32 fresnel = fresnelOffset == 0 ? v : lightingTable + fresnelOffset + 0x14;
    if (fresnel != 0) {
        s32 fresnelSampler = fresnelOffset == 0 ? v : lightingTable + fresnelOffset + 0x14;
        s32 fresnelTableOffset = field<s32>(fresnelSampler, 0x8);
        s32 fresnelTable = fresnelTableOffset == 0 ? v : fresnelSampler + fresnelTableOffset + 8;
        if (fresnelTable != 0 && (field<s32>(fresnelTable, 0x0) & 0x40000000) != 0) v = fresnelTable;
        fresnelHandle = (nw::gfx::ResReferenceLookupTable*)v;
        if (v != 0) hash ^= ror((s32)nw::gfx::dereferenceLookupTable(&fresnelHandle), 0xC);
    }
    material->mData->mFragmentLightingTableHash = hash;
}
