#include "Library/Nn/NngxUniformAndProgram.hpp"

#include "Demo/DemoEndRoll.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmDirectorNrvUnused1.hpp"
#include "Library/Audio/BgmDirectorNrvUnused2.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPause.hpp"
#include "Library/Nerve/al__BgmDirectorNrvStop.hpp"
#include "Library/Nn/AttributeBinding.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxUniform.hpp"
#include "Library/Nn/Program.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/Shader.hpp"
#include "Library/Nn/Uniform.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern s32 data_00420164[];
extern const char* data_00420168;

bool al::BgmDirector::isEnableStart()
{
    s32 isEnable;
    if (!al::isNerve((al::LiveActor*)this, &data_003E2B38) && !al::isNerve((al::LiveActor*)this, &sBgmDirectorNrvPause) && !al::isNerve((al::LiveActor*)this, &data_003E2B44) && !al::isNerve((al::LiveActor*)this, &sBgmDirectorNrvStop)) {
        isEnable = 1;
    } else {
        isEnable = 0;
    }
    return isEnable;
}

void glUniform3i(s32 location, s32 x, s32 y, s32 z)
{
    s32 values[3];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    nngx::setUniformInts(location, values, 3, 1);
}

void glUniform1i(s32 location, s32 x)
{
    s32 value;
    value = x;
    nngx::setUniformInts(location, &value, 1, 1);
}

void glUniform4f(s32 location, f32 x, f32 y, f32 z, f32 w)
{
    f32 values[4];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
    nngx::setUniformFloats(location, (f32*)values, 4, 1, false, false);
}

s32 glGetUniformLocation(s32 program, const char* name)
{
    s32 uniformIndex;
    s32 firstReservedUniform;
    const char* uniformName;
    s32 vertexEntry;
    nngx::Program* programObj = sProgramState->mPrograms[(program & 0x1FF)];
    if (programObj) {
        while (programObj->mId != program) {
            programObj = programObj->mNext;
            if (!programObj) break;
        }
    }
    for (uniformIndex = 0; (u32)programObj->mUniformNum > (u32)uniformIndex; uniformIndex++) {
        if (!programObj->mHasGeometryShader) {
            firstReservedUniform = programObj->mFirstReservedUniform;
            if ((u32)firstReservedUniform <= (u32)uniformIndex) goto L3C;
        } else if ((u32)programObj->mFirstGeometryUniform <= (u32)uniformIndex) {
            firstReservedUniform = programObj->mFirstReservedUniform;
            if ((u32)firstReservedUniform <= (u32)uniformIndex) goto L3C;
            s32 geometryEntry = programObj->mGeometryEntry;
            uniformName = &programObj->mShaderBinary->mEntries[geometryEntry].mSymbolNames[programObj->mUniforms[uniformIndex].mNameOffset];
            goto L40;
        }
        vertexEntry = programObj->mVertexEntry;
        uniformName = &programObj->mShaderBinary->mEntries[vertexEntry].mSymbolNames[programObj->mUniforms[uniformIndex].mNameOffset];
        goto L40;
    L3C:;
        uniformName = (const char*)((s32*)&data_00420168)[uniformIndex * 3 + firstReservedUniform * -3];
    L40:;
        s32 compareResult = strcmp(name, uniformName);
        if (compareResult == 0) break;
    }
    return programObj->mUniformNum != uniformIndex ? programObj->mUniforms[uniformIndex].mLocation : -1;
}

s32 glGetAttribLocation(s32 program, const char* name)
{
    s32 location = -1;
    nngx::Program* programObj = sProgramState->mPrograms[(program & (u32)location >> 0x17)];
    if (programObj) {
        while (programObj->mId != program) {
            programObj = programObj->mNext;
            if (!programObj) break;
        }
    }
    for (s32 i = 0; i < 0xC; i++) {
        s32 attribute = (s32)((u8*)programObj + i * 12);
        if (field<s32>(attribute, 0x358) != -1) {
            s32 vertexEntry = programObj->mVertexEntry;
            if (strcmp(&programObj->mShaderBinary->mEntries[vertexEntry].mSymbolNames[field<s32>(attribute, 0x35C)], name) == 0) {
                location = i;
                break;
            }
        }
    }
    return location;
}

void glTexImage1D(s32 target, s32 level, s32 internalFormat, s32 width, s32 border, s32 format, s32 type, void* data)
{
    nngx::ContextState* context = sContextState;
    if ((u32)(target - 0x6610) <= 0x1F && width != 0) {
        s32 lut = field<s32>(field<s32>(sTextureState, target * 4 - 0x19018), 0x0);
        field<s32>(lut, 0x81C) = -1;
        memcpy((void*)(lut + 4), data, width << 2);
        s32* loadedLut = &context->mLoadedLuts[0];
        s32* lutUpdateNum = &context->mLutUpdateNums[0];
        s32 restNum = 0x21;
        do {
            if (*loadedLut == field<s32>(context, target * 4 - 0x197CC)) {
                *loadedLut = 0;
                *lutUpdateNum = 0;
            }
            restNum--;
            loadedLut = &loadedLut[1];
            lutUpdateNum = &lutUpdateNum[1];
        } while (restNum != 0);
        context->mDirtyFlags |= 0x4000;
    }
}

void glUseProgram(s32 program)
{
    nngx::ContextState* context = sContextState;
    nngx::ProgramState* programState = sProgramState;
    if (program == 0) {
        nngx::Program* deletedProgram = programState->mCurrentProgram;
        if (deletedProgram && deletedProgram->mIsDeleteRequested) {
            nngx::destroyProgram(deletedProgram->mId);
            sProgramState->unk4 = NULL;
        }
        sProgramState->mCurrentProgram = NULL;
        context->mCurrentProgram = 0;
        context->mHasGeometryShader = false;
        return;
    }
    nngx::Program* newProgram = programState->mPrograms[(program & 0x1FF)];
    if (newProgram) {
        while (newProgram->mId != program) {
            newProgram = newProgram->mNext;
            if (!newProgram) break;
        }
    }
    nngx::Program* oldProgram = programState->mCurrentProgram;
    s32 dirtyFlags = context->mDirtyFlags;
    if (oldProgram != newProgram) dirtyFlags |= 0x8000;
    if (oldProgram && newProgram->mShaderBinary == oldProgram->mShaderBinary) {
        bool hasGeometryShader = newProgram->mHasGeometryShader;
        if (newProgram->mVertexEntry != oldProgram->mVertexEntry) dirtyFlags |= 0x200000;
        if (!hasGeometryShader) {
            if (oldProgram->mHasGeometryShader) dirtyFlags |= 0x1200000;
        } else if (!oldProgram->mHasGeometryShader) {
            dirtyFlags |= 0xC00000;
        } else if (newProgram->mGeometryEntry != oldProgram->mGeometryEntry) {
            dirtyFlags |= 0x400000;
        }
    } else {
        dirtyFlags |= 0x1F00000;
    }
    context->mDirtyFlags = dirtyFlags;
    nngx::Program* previousProgram = programState->mCurrentProgram;
    if (previousProgram && (previousProgram != newProgram || newProgram->mIsShaderChanged != 1)) {
        if (previousProgram != newProgram) {
            newProgram->mVertexUniformDirtyBits[0] = -1;
            newProgram->mVertexUniformDirtyBits[1] = -1;
            newProgram->mVertexUniformDirtyBits[2] = -1;
            s32 j = 3;
            s32* p2 = &newProgram->mRegisterValues[188];
            if (newProgram->mHasGeometryShader) {
                newProgram->mGeometryUniformDirtyBits[0] = -1;
                newProgram->mGeometryUniformDirtyBits[1] = -1;
                newProgram->mGeometryUniformDirtyBits[2] = -1;
            }
            do {
                p2[1] = -1;
                j--;
                p2[2] = -1;
                p2 = &p2[2];
            } while (j != 0);
            if ((newProgram->mRegisterValues[43] & 1) != 0) context->mDirtyFlags |= 8;
            if (newProgram->mProcTexSamplerType != 0) context->mDirtyFlags |= 32;
            if ((newProgram->mRegisterValues[80] & 1) != 0) context->mDirtyFlags |= 16;
            if ((newProgram->mRegisterValues[80] & 2) != 0) context->mDirtyFlags |= 0x2000000;
            if (context->mIsDepthTestEnabled) context->mDirtyFlags |= 0x100;
            if (newProgram->mWScale == 0.0f) context->mDirtyFlags |= 4;
        }
    } else {
        newProgram->mVertexUniformDirtyBits[0] = -1;
        newProgram->mVertexUniformDirtyBits[1] = -1;
        newProgram->mVertexUniformDirtyBits[2] = -1;
        s32 i = 3;
        s32* p = &newProgram->mRegisterValues[188];
        if (newProgram->mHasGeometryShader) {
            newProgram->mGeometryUniformDirtyBits[0] = -1;
            newProgram->mGeometryUniformDirtyBits[1] = -1;
            newProgram->mGeometryUniformDirtyBits[2] = -1;
        }
        do {
            p[1] = -1;
            i--;
            p[2] = -1;
            p = &p[2];
        } while (i != 0);
        context->mDirtyFlags |= 0x200013C;
    }
    s32 samplerType0 = newProgram->mTextureSamplerTypes[0];
    if (samplerType0 != 0x6E01) {
        if (samplerType0 > 0x6E01) {
            if (samplerType0 - 0x6E01 != 1 && samplerType0 - 0x8501 != 0x12) goto LBF;
            if (context->mIsTexture2DEnabled[0]) {
                context->mIsTexture2DEnabled[0] = false;
                context->mDirtyFlags |= 0x400;
            }
            if (context->mIsTextureCubeEnabled[0] == 1) goto LBF;
            context->mIsTextureCubeEnabled[0] = true;
            context->mDirtyFlags |= 0x400;
            goto LBF;
        }
        if (samplerType0 == 0) {
            if (context->mIsTexture2DEnabled[0]) {
                context->mIsTexture2DEnabled[0] = false;
                context->mDirtyFlags |= 0x400;
            }
            if (!context->mIsTextureCubeEnabled[0]) goto LBF;
            goto LA8;
        }
        if (samplerType0 - 0xD00 != 0xE1 && samplerType0 - 0x6DE1 != 0x1F) goto LBF;
    }
    if (context->mIsTexture2DEnabled[0] != 1) {
        context->mIsTexture2DEnabled[0] = true;
        context->mDirtyFlags |= 0x400;
    }
    if (!context->mIsTextureCubeEnabled[0]) goto LBF;
LA8:;
    context->mIsTextureCubeEnabled[0] = false;
    context->mDirtyFlags |= 0x400;
LBF:;
    s32 newSamplerType0 = newProgram->mTextureSamplerTypes[0];
    if (context->mTextureSamplerTypes[0] != newSamplerType0) {
        context->mTextureSamplerTypes[0] = newSamplerType0;
        context->mDirtyFlags |= 0x400;
    }
    s32 samplerType1 = newProgram->mTextureSamplerTypes[1];
    if (samplerType1 == 0) {
        if (context->mIsTexture2DEnabled[1]) {
            context->mIsTexture2DEnabled[1] = false;
            context->mDirtyFlags |= 0x800;
        }
    } else if (samplerType1 - 0xD00 == 0xE1 && context->mIsTexture2DEnabled[1] != 1) {
        context->mIsTexture2DEnabled[1] = true;
        context->mDirtyFlags |= 0x800;
    }
    s32 newSamplerType1 = newProgram->mTextureSamplerTypes[1];
    if (context->mTextureSamplerTypes[1] != newSamplerType1) {
        context->mTextureSamplerTypes[1] = newSamplerType1;
        context->mDirtyFlags |= 0x800;
    }
    s32 samplerType2 = newProgram->mTextureSamplerTypes[2];
    if (samplerType2 == 0) {
        if (context->mIsTexture2DEnabled[2]) {
            context->mIsTexture2DEnabled[2] = false;
            context->mDirtyFlags |= 0x1000;
        }
    } else if (samplerType2 - 0xD00 == 0xE1 && context->mIsTexture2DEnabled[2] != 1) {
        context->mIsTexture2DEnabled[2] = true;
        context->mDirtyFlags |= 0x1000;
    }
    s32 newSamplerType2 = newProgram->mTextureSamplerTypes[2];
    if (context->mTextureSamplerTypes[2] != newSamplerType2) {
        context->mTextureSamplerTypes[2] = newSamplerType2;
        context->mDirtyFlags |= 0x1000;
    }
    newProgram->mIsShaderChanged = false;
    nngx::Program* replacedProgram = programState->mCurrentProgram;
    if (replacedProgram) {
        if (replacedProgram != newProgram && replacedProgram->mFragmentOperationMode != newProgram->mFragmentOperationMode) {
            context->mDirtyFlags |= 0x100;
            if (!programState->mCurrentProgram) goto L106;
        }
        nngx::Program* unusedProgram = programState->mCurrentProgram;
        if (unusedProgram->mIsDeleteRequested && unusedProgram != newProgram) nngx::destroyProgram(unusedProgram->mId);
    }
L106:;
    sProgramState->mCurrentProgram = newProgram;
    context->mCurrentProgram = program;
    context->mHasGeometryShader = newProgram->mHasGeometryShader;
}

void glLinkProgram(s32 program)
{
    s32 outputMapStart[1];
    s32 geometryRegisterBits[3];
    s32 vertexRegisterBits[3];
    s32 uniformTable[11];
    s32 vertexUniforms[101];
    s32 geometryUniforms[823];
    s32 vertexTypeBits;
    s32 geometryTypeBits;
    s32 reservedLocation;
    s32 outputAttributeClock;
    nngx::ShaderEntry* geometryEntry = NULL;
    nngx::Program* programObj = sProgramState->mPrograms[(program & 0x1FF)];
    if (programObj) {
        while (programObj->mId != program) {
            programObj = programObj->mNext;
            if (!programObj) break;
        }
    }
    programObj->mIsLinked = false;
    if (!programObj->mIsDeleteRequested) {
        nngx::Shader* vertexShader = programObj->mVertexShader;
        if (vertexShader && programObj->mFragmentShader != 0) {
            nngx::ShaderBinary* binary = vertexShader->mBinary;
            if (binary) {
                nngx::Shader* geometryShader = programObj->mGeometryShader;
                if (!geometryShader || geometryShader->mBinary == binary) {
                    s32 vertexEntryIndex = vertexShader->mEntryIndex;
                    nngx::ShaderEntry* vertexEntry = &binary->mEntries[vertexEntryIndex];
                    if (geometryShader) {
                        s32 geometryEntryIndex = geometryShader->mEntryIndex;
                        geometryEntry = &geometryShader->mBinary->mEntries[geometryEntryIndex];
                    }
                    field<s32>(geometryUniforms, 0x184) = 0;
                    field<s32>(geometryUniforms, 0x0) = 0;
                    field<s32>(vertexUniforms, 0x184) = 0;
                    field<s32>(vertexUniforms, 0x0) = 0;
                    field<s32>(uniformTable, 0x24) = 0;
                    field<s32>(uniformTable, 0x1C) = 0;
                    vertexRegisterBits[0] = 0;
                    vertexRegisterBits[1] = 0;
                    vertexRegisterBits[2] = 0;
                    geometryRegisterBits[0] = 0;
                    geometryRegisterBits[1] = 0;
                    geometryRegisterBits[2] = 0;
                    for (s32 vertexUniformIndex = 0; (u32)vertexEntry->mUniformNum > (u32)vertexUniformIndex; vertexUniformIndex++) {
                        void* uniforms = vertexEntry->mUniforms;
                        s32 uniformWord = vertexUniformIndex * 5;
                        s32 uniformType = field<s32>(uniforms, uniformWord * 4);
                        if (uniformType - 0x8800 != 0x354 && uniformType - 0x8B00 != 0x56) {
                            s32 registerNumOffset = (uniformWord << 2) + 16;
                            s32 registerNum = field<s32>(uniforms, registerNumOffset);
                            if (registerNum != 0) {
                                s32 registerCount = registerNum & 1;
                                s32 registerOffset = 0;
                                if (registerCount == 1) {
                                    s32 firstRegister = field<s32>(uniforms, uniformWord * 4 + 0x4);
                                    vertexRegisterBits[(firstRegister >> 5)] = vertexRegisterBits[(firstRegister >> 5)] | lsl(1, firstRegister & 0x1F);
                                    registerOffset = 1;
                                }
                                if ((u32)field<s32>(vertexEntry->mUniforms, registerNumOffset) > (u32)registerCount) {
                                    s32 firstRegisterOffset = (uniformWord << 2) + 4;
                                    do {
                                        registerCount += 2;
                                        s32 vertexRegister0 = field<s32>(vertexEntry->mUniforms, firstRegisterOffset) + registerOffset;
                                        vertexRegisterBits[(vertexRegister0 >> 5)] = vertexRegisterBits[(vertexRegister0 >> 5)] | lsl(1, vertexRegister0 & 0x1F);
                                        s32 vertexRegister1 = field<s32>(vertexEntry->mUniforms, firstRegisterOffset) + registerOffset + 1;
                                        registerOffset += 2;
                                        vertexRegisterBits[(vertexRegister1 >> 5)] = vertexRegisterBits[(vertexRegister1 >> 5)] | lsl(1, vertexRegister1 & 0x1F);
                                    } while ((u32)field<s32>(vertexEntry->mUniforms, registerNumOffset) > (u32)registerCount);
                                }
                            }
                        }
                    }
                    for (s32 vertexBitsIndex = 0; (u32)vertexBitsIndex < 3; vertexBitsIndex++) {
                        s32 vertexBit = 0;
                        s32 vertexBits = vertexRegisterBits[vertexBitsIndex];
                        while (vertexBits != 0) {
                            if ((vertexBits & 1) != 0) {
                                field<s32>(uniformTable, field<s32>(vertexUniforms, 0x184) * 4 + 0x30) = vertexBit + (vertexBitsIndex << 5);
                                field<s32>(vertexUniforms, 0x184)++;
                            }
                            vertexBit++;
                            vertexBits = (u32)vertexBits >> 1;
                            if ((u32)vertexBit >= 32) break;
                        }
                    }
                    field<s32>(uniformTable, 0x20) = vertexEntry->mUniformNum;
                    if (field<s32>(vertexUniforms, 0x184) != 0) {
                        void* sNngxAllocator2 = sNngxAllocator;
                        void* newVertexValues = sNngxAllocator2;
                        if (sNngxAllocator2) newVertexValues = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, field<s32>(vertexUniforms, 0x184) << 4);
                        field<s32>(vertexUniforms, 0x0) = (s32)newVertexValues;
                        __aeabi_memclr((void*)field<s32>(vertexUniforms, 0x0), field<s32>(vertexUniforms, 0x184) << 4);
                    }
                    if (programObj->mGeometryShader) {
                        for (s32 geometryUniformIndex = 0; (u32)geometryEntry->mUniformNum > (u32)geometryUniformIndex; geometryUniformIndex++) {
                            void* uniforms2 = geometryEntry->mUniforms;
                            s32 geometryUniformWord = geometryUniformIndex * 5;
                            s32 geometryUniformType = field<s32>(uniforms2, geometryUniformWord * 4);
                            if (geometryUniformType - 0x8800 != 0x354 && geometryUniformType - 0x8B00 != 0x56) {
                                s32 geometryRegisterNumOffset = (geometryUniformWord << 2) + 16;
                                s32 geometryRegisterNum = field<s32>(uniforms2, geometryRegisterNumOffset);
                                if (geometryRegisterNum != 0) {
                                    s32 geometryRegisterCount = geometryRegisterNum & 1;
                                    s32 geometryRegisterOffset = 0;
                                    if (geometryRegisterCount == 1) {
                                        s32 firstGeometryRegister = field<s32>(uniforms2, geometryUniformWord * 4 + 0x4);
                                        geometryRegisterBits[(firstGeometryRegister >> 5)] = geometryRegisterBits[(firstGeometryRegister >> 5)] | lsl(1, firstGeometryRegister & 0x1F);
                                        geometryRegisterOffset = 1;
                                    }
                                    if ((u32)field<s32>(geometryEntry->mUniforms, geometryRegisterNumOffset) > (u32)geometryRegisterCount) {
                                        s32 firstGeometryRegisterOffset = (geometryUniformWord << 2) + 4;
                                        do {
                                            geometryRegisterCount += 2;
                                            s32 geometryRegister0 = field<s32>(geometryEntry->mUniforms, firstGeometryRegisterOffset) + geometryRegisterOffset;
                                            geometryRegisterBits[(geometryRegister0 >> 5)] = geometryRegisterBits[(geometryRegister0 >> 5)] | lsl(1, geometryRegister0 & 0x1F);
                                            s32 geometryRegister1 = field<s32>(geometryEntry->mUniforms, firstGeometryRegisterOffset) + geometryRegisterOffset + 1;
                                            geometryRegisterOffset += 2;
                                            geometryRegisterBits[(geometryRegister1 >> 5)] = geometryRegisterBits[(geometryRegister1 >> 5)] | lsl(1, geometryRegister1 & 0x1F);
                                        } while ((u32)field<s32>(geometryEntry->mUniforms, geometryRegisterNumOffset) > (u32)geometryRegisterCount);
                                    }
                                }
                            }
                        }
                        for (s32 geometryBitsIndex = 0; (u32)geometryBitsIndex < 3; geometryBitsIndex++) {
                            s32 geometryBits = geometryRegisterBits[geometryBitsIndex];
                            s32 geometryBit = 0;
                            while (geometryBits != 0) {
                                if ((geometryBits & 1) != 0) {
                                    field<s32>(uniformTable, field<s32>(geometryUniforms, 0x184) * 4 + 0x1C4) = geometryBit + (geometryBitsIndex << 5);
                                    field<s32>(geometryUniforms, 0x184)++;
                                }
                                geometryBit++;
                                geometryBits = (u32)geometryBits >> 1;
                                if ((u32)geometryBit >= 32) break;
                            }
                        }
                        s32 vertexUniformNum = field<s32>(uniformTable, 0x20);
                        field<s32>(uniformTable, 0x24) = vertexUniformNum;
                        field<s32>(uniformTable, 0x20) = geometryEntry->mUniformNum + vertexUniformNum;
                        if (field<s32>(geometryUniforms, 0x184) != 0) {
                            void* sNngxAllocator3 = sNngxAllocator;
                            void* newGeometryValues = sNngxAllocator3;
                            if (sNngxAllocator3) newGeometryValues = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, 0x100, 0, field<s32>(geometryUniforms, 0x184) << 4);
                            field<s32>(geometryUniforms, 0x0) = (s32)newGeometryValues;
                            __aeabi_memclr((void*)field<s32>(geometryUniforms, 0x0), field<s32>(geometryUniforms, 0x184) << 4);
                        }
                    }
                    s32 uniformNum = field<s32>(uniformTable, 0x20);
                    if ((u32)uniformNum <= 0x800) {
                        field<s32>(uniformTable, 0x28) = uniformNum;
                        field<s32>(uniformTable, 0x20) += 0x129;
                        void* sNngxAllocator4 = sNngxAllocator;
                        void* newUniforms = sNngxAllocator4;
                        if (sNngxAllocator4) {
                            s32 v30 = field<s32>(uniformTable, 0x20);
                            newUniforms = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator4)(0x10000, 0x100, 0, v30 * 0xC);
                        }
                        field<s32>(uniformTable, 0x1C) = (s32)newUniforms;
                        if (!newUniforms) goto L13E;
                        s32 v32 = field<s32>(uniformTable, 0x20);
                        __aeabi_memclr((void*)field<s32>(uniformTable, 0x1C), v32 * 0xC);
                    }
                    if (field<s32>(uniformTable, 0x1C) != 0) {
                        nngx::Uniform* uniforms3 = programObj->mUniforms;
                        if (uniforms3) {
                            void* sNngxDeallocator2 = sNngxDeallocator;
                            if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)uniforms3);
                            programObj->mUniforms = NULL;
                        }
                        f32* vertexUniformValues = programObj->mVertexUniformValues;
                        if (vertexUniformValues) {
                            void* sNngxDeallocator3 = sNngxDeallocator;
                            if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, (s32)vertexUniformValues);
                            programObj->mVertexUniformValues = NULL;
                        }
                        programObj->mVertexUniformRegisterNum = 0;
                        programObj->mVertexUniformDirtyBits[0] = 0;
                        programObj->mVertexUniformDirtyBits[1] = 0;
                        programObj->mVertexUniformDirtyBits[2] = 0;
                        f32* geometryUniformValues = programObj->mGeometryUniformValues;
                        if (geometryUniformValues) {
                            void* sNngxDeallocator4 = sNngxDeallocator;
                            if (sNngxDeallocator4) ((void (*)(s32, s32, s32, s32))sNngxDeallocator4)(0x10000, 0x100, 0, (s32)geometryUniformValues);
                            programObj->mGeometryUniformValues = NULL;
                        }
                        programObj->mGeometryUniformRegisterNum = 0;
                        programObj->mGeometryUniformDirtyBits[0] = 0;
                        programObj->mGeometryUniformDirtyBits[1] = 0;
                        programObj->mGeometryUniformDirtyBits[2] = 0;
                        s32* p4 = &programObj->mGeometryUniformDirtyBits[1];
                        s32 index = 6;
                        do {
                            p4[3] = -1;
                            index--;
                            p4[6] = -1;
                            p4 = &p4[6];
                        } while (index != 0);
                        s32 vertexValueNum = field<s32>(vertexUniforms, 0x184);
                        programObj->mVertexUniformRegisterNum = vertexValueNum;
                        if (vertexValueNum != 0) {
                            s32 srcVertexRegister = (s32)vertexUniforms;
                            f32** dstVertexRegister = &programObj->mVertexUniformValues;
                            if ((vertexValueNum & 1) != 0) {
                                srcVertexRegister += 4;
                                dstVertexRegister[1] = (f32*)field<s32>(vertexUniforms, 0x4);
                                dstVertexRegister = &dstVertexRegister[1];
                            }
                            s32 vertexUniformRegisterNum = programObj->mVertexUniformRegisterNum;
                            index = (u32)vertexUniformRegisterNum >> 1;
                            if (index != 0) {
                                do {
                                    index--;
                                    dstVertexRegister[1] = (f32*)field<s32>(srcVertexRegister, 0x4);
                                    s32 v44 = field<s32>(srcVertexRegister, 0x8);
                                    srcVertexRegister += 8;
                                    dstVertexRegister[2] = (f32*)v44;
                                    dstVertexRegister = &dstVertexRegister[2];
                                } while (index != 0);
                            }
                        }
                        programObj->mVertexUniformValues = (f32*)field<s32>(vertexUniforms, 0x0);
                        s32 geometryValueNum = field<s32>(geometryUniforms, 0x184);
                        programObj->mGeometryUniformRegisterNum = geometryValueNum;
                        if (geometryValueNum != 0) {
                            s32 srcGeometryRegister = (s32)geometryUniforms;
                            f32** dstGeometryRegister = &programObj->mGeometryUniformValues;
                            if ((geometryValueNum & 1) != 0) {
                                srcGeometryRegister += 4;
                                dstGeometryRegister[1] = (f32*)field<s32>(geometryUniforms, 0x4);
                                dstGeometryRegister = &dstGeometryRegister[1];
                            }
                            s32 geometryUniformRegisterNum = programObj->mGeometryUniformRegisterNum;
                            index = (u32)geometryUniformRegisterNum >> 1;
                            if (index != 0) {
                                do {
                                    index--;
                                    dstGeometryRegister[1] = (f32*)field<s32>(srcGeometryRegister, 0x4);
                                    s32 v47 = field<s32>(srcGeometryRegister, 0x8);
                                    srcGeometryRegister += 8;
                                    dstGeometryRegister[2] = (f32*)v47;
                                    dstGeometryRegister = &dstGeometryRegister[2];
                                } while (index != 0);
                            }
                        }
                        programObj->mGeometryUniformValues = (f32*)field<s32>(geometryUniforms, 0x0);
                        programObj->mFirstGeometryUniform = field<s32>(uniformTable, 0x24);
                        programObj->mFirstReservedUniform = field<s32>(uniformTable, 0x28);
                        programObj->mUniformNum = field<s32>(uniformTable, 0x20);
                        programObj->mUniforms = (nngx::Uniform*)field<s32>(uniformTable, 0x1C);
                        s32 locationBase = (0 | program << 0x13) & (-0x3FF81);
                        if (vertexEntry->mUniformNum != 0) {
                            do {
                                void* uniforms4 = vertexEntry->mUniforms;
                                s32 srcUniformWord = index * 5;
                                s32 uniformLocation = locationBase | 0x3FFFF & index << 7;
                                s32 srcUniformType = field<s32>(uniforms4, srcUniformWord * 4);
                                s32 uniformInfo = 0xFE0000 & field<s32>(uniforms4, srcUniformWord * 4 + 0x10) << 0x11 | 0x1800 & field<s32>(uniforms4, srcUniformWord * 4 + 0x8) << 0xB;
                                if (srcUniformType == 0x8B54) {
                                    uniformInfo = uniformInfo & 0xFF9FFF | 0x14000 | field<s32>(uniforms4, srcUniformWord * 4 + 0x4) << 0x18;
                                } else if (srcUniformType > 0x8B54) {
                                    if (srcUniformType - 0x8B54 == 2) {
                                        uniformInfo = uniformInfo & 0xFFFFFF | 0x10000 | field<s32>(uniforms4, srcUniformWord * 4 + 0x4) << 0x18;
                                    } else {
                                        if (srcUniformType - 0x8B54 == 6) {
                                            vertexTypeBits = uniformInfo & ~0x6000 | 0x2000;
                                        } else {
                                            if (srcUniformType - 0x8B54 != 7) {
                                                if (srcUniformType - 0x8B54 != 8) goto L207;
                                                uniformInfo |= 0xE000;
                                                goto L207;
                                            }
                                            vertexTypeBits = uniformInfo & ~0x6000 | 0x4000;
                                        }
                                        uniformInfo = vertexTypeBits | 0x8000;
                                    }
                                } else if (srcUniformType - 0x1400 != 6) {
                                    if (srcUniformType - 0x8B06 == 0x4A) {
                                        uniformInfo = uniformInfo & ~0x6000 | 0x2000;
                                    } else if (srcUniformType - 0x8B50 == 1) {
                                        uniformInfo = uniformInfo & ~0x6000 | 0x4000;
                                    } else if (srcUniformType - 0x8B50 == 2) {
                                        uniformInfo |= 0x6000;
                                    }
                                }
                            L207:;
                                if ((uniformInfo & 0x10000) == 0) {
                                    s32 vertexUniformRegisterNum2 = programObj->mVertexUniformRegisterNum;
                                    s32 valueIndex = 0;
                                    if (vertexUniformRegisterNum2 != 0) {
                                        s32 srcRegister = field<s32>(uniforms4, srcUniformWord * 4 + 0x4);
                                        while (srcRegister != programObj->mVertexUniformRegisters[valueIndex]) {
                                            valueIndex++;
                                            if ((u32)vertexUniformRegisterNum2 <= (u32)valueIndex) goto L218;
                                        }
                                        uniformInfo = uniformInfo & 0xFFFFFF | valueIndex << 0x18;
                                    }
                                }
                            L218:;
                                s32 v56 = index * 3;
                                s32 nameOffset = field<s32>(uniforms4, srcUniformWord * 4 + 0xC);
                                index++;
                                s32 dstUniform = (s32)((u8*)programObj->mUniforms + v56 * 4);
                                field<s32>(dstUniform, 0x8) = uniformInfo;
                                field<s32>(dstUniform, 0x4) = nameOffset;
                                field<s32>(dstUniform, 0x0) = uniformLocation;
                            } while ((u32)vertexEntry->mUniformNum > (u32)index);
                        }
                        if (programObj->mGeometryShader) {
                            s32 srcGeometryUniform = 0;
                            if (geometryEntry->mUniformNum != 0) {
                                do {
                                    s32 srcGeometryWord = srcGeometryUniform * 5;
                                    s32 dstUniformIndex = programObj->mFirstGeometryUniform + srcGeometryUniform;
                                    vertexRegisterBits[2] = 0x3FFFF & dstUniformIndex << 7 | locationBase;
                                    void* uniforms5 = geometryEntry->mUniforms;
                                    s32 srcGeometryType = field<s32>(uniforms5, srcGeometryWord * 4);
                                    s32 geometryUniformInfo = 0xFE0000 & field<s32>(uniforms5, srcGeometryWord * 4 + 0x10) << 0x11 | (0x1800 & field<s32>(uniforms5, srcGeometryWord * 4 + 0x8) << 0xB | 0x400);
                                    if (srcGeometryType == 0x8B54) {
                                        geometryUniformInfo = geometryUniformInfo & 0xFF9FFF | 0x14000 | field<s32>(uniforms5, srcGeometryWord * 4 + 0x4) << 0x18;
                                    } else if (srcGeometryType > 0x8B54) {
                                        if (srcGeometryType - 0x8B54 == 2) {
                                            geometryUniformInfo = geometryUniformInfo & 0xFFFFFF | 0x10000 | field<s32>(uniforms5, srcGeometryWord * 4 + 0x4) << 0x18;
                                        } else {
                                            if (srcGeometryType - 0x8B54 == 6) {
                                                geometryTypeBits = geometryUniformInfo & ~0x6000 | 0x2000;
                                            } else {
                                                if (srcGeometryType - 0x8B54 != 7) {
                                                    if (srcGeometryType - 0x8B54 != 8) goto L271;
                                                    geometryUniformInfo |= 0xE000;
                                                    goto L271;
                                                }
                                                geometryTypeBits = geometryUniformInfo & ~0x6000 | 0x4000;
                                            }
                                            geometryUniformInfo = geometryTypeBits | 0x8000;
                                        }
                                    } else if (srcGeometryType - 0x1400 != 6) {
                                        if (srcGeometryType - 0x8B06 == 0x4A) {
                                            geometryUniformInfo = geometryUniformInfo & ~0x6000 | 0x2000;
                                        } else if (srcGeometryType - 0x8B50 == 1) {
                                            geometryUniformInfo = geometryUniformInfo & ~0x6000 | 0x4000;
                                        } else if (srcGeometryType - 0x8B50 == 2) {
                                            geometryUniformInfo |= 0x6000;
                                        }
                                    }
                                L271:;
                                    if ((geometryUniformInfo & 0x10000) == 0) {
                                        s32 geometryUniformRegisterNum2 = programObj->mGeometryUniformRegisterNum;
                                        s32 geometryValueIndex = 0;
                                        if (geometryUniformRegisterNum2 != 0) {
                                            s32 srcGeometryFirstRegister = field<s32>(uniforms5, srcGeometryWord * 4 + 0x4);
                                            while (srcGeometryFirstRegister != programObj->mGeometryUniformRegisters[geometryValueIndex]) {
                                                geometryValueIndex++;
                                                if ((u32)geometryUniformRegisterNum2 <= (u32)geometryValueIndex) goto L282;
                                            }
                                            geometryUniformInfo = geometryUniformInfo & 0xFFFFFF | geometryValueIndex << 0x18;
                                        }
                                    }
                                L282:;
                                    s32 geometryNameOffset = field<s32>(uniforms5, srcGeometryWord * 4 + 0xC);
                                    srcGeometryUniform++;
                                    nngx::Uniform* uniform = &programObj->mUniforms[dstUniformIndex];
                                    uniform->mInfo = geometryUniformInfo;
                                    uniform->mNameOffset = geometryNameOffset;
                                    uniform->mLocation = vertexRegisterBits[2];
                                } while ((u32)geometryEntry->mUniformNum > (u32)srcGeometryUniform);
                            }
                        }
                        s32 reservedUniform = programObj->mFirstReservedUniform;
                        while ((u32)programObj->mUniformNum > (u32)reservedUniform) {
                            s32 reservedIndex = reservedUniform - programObj->mFirstReservedUniform;
                            s32 reservedLocationBase = 0 | (u16)reservedIndex << 2 | program << 0x13 | 0x40000;
                            s32 reservedTypeIndex = (u32)(reservedLocationBase << 0xE) >> 16;
                            switch (data_00420164[reservedTypeIndex * 3] - 0x8B50) {
                            case 0: case 3:
                                reservedLocation = reservedLocationBase & ~3 | 1;
                                break;
                            case 1: case 4:
                                reservedLocation = reservedLocationBase & ~3 | 2;
                                break;
                            case 2: case 5:
                                reservedLocation = reservedLocationBase | 3;
                                break;
                            default:
                                reservedLocation = reservedLocationBase & ~3;
                                break;
                            }
                            s32 v72 = reservedUniform * 3;
                            reservedUniform++;
                            s32 dstReservedUniform = (s32)((u8*)programObj->mUniforms + v72 * 4);
                            field<s32>(dstReservedUniform, 0x0) = reservedLocation;
                            field<s32>(dstReservedUniform, 0x4) = reservedIndex;
                            field<s32>(dstReservedUniform, 0x8) = 0;
                        }
                        nngx::AttributeBinding* attributeBindings = programObj->mAttributeBindings;
                        s32 boundAttributeBits = 0;
                        while (attributeBindings) {
                            for (s32 boundAttribute = 0; (u32)boundAttribute < 16; boundAttribute++) {
                                s32 boundAttributeEntry = (s32)((u8*)vertexEntry + boundAttribute * 8);
                                if (field<s32>(boundAttributeEntry, 0x60) != 0 && strcmp(&vertexEntry->mSymbolNames[field<s32>(boundAttributeEntry, 0x64)], attributeBindings->mName) == 0) {
                                    s32 location = attributeBindings->mLocation;
                                    boundAttributeBits |= lsl(1, boundAttribute);
                                    programObj->mVertexAttributes[location].mRegister = boundAttribute;
                                    s32 location2 = attributeBindings->mLocation;
                                    programObj->mVertexAttributes[location2].mType = vertexEntry->mAttributes[boundAttribute].mType;
                                    s32 location3 = attributeBindings->mLocation;
                                    programObj->mVertexAttributes[location3].mNameOffset = field<s32>(boundAttributeEntry, 0x64);
                                    break;
                                }
                            }
                            attributeBindings = attributeBindings->mNext;
                        }
                        for (s32 freeAttribute = 0; (u32)freeAttribute < 16; freeAttribute++) {
                            s32 freeAttributeEntry = (s32)((u8*)vertexEntry + freeAttribute * 8);
                            s32 freeAttributeType = field<s32>(freeAttributeEntry, 0x60);
                            if (freeAttributeType != 0) {
                                s32 freeAttributeBit = lsl(1, freeAttribute);
                                s32 freeLocation = freeAttributeBit & boundAttributeBits;
                                if (freeLocation == 0) {
                                    while (programObj->mVertexAttributes[freeLocation].mRegister != -1) {
                                        freeLocation++;
                                        if ((u32)freeLocation >= 0xC) goto L301;
                                    }
                                    boundAttributeBits |= freeAttributeBit;
                                    s32 freeLocationEntry = (s32)((u8*)programObj + freeLocation * 12);
                                    field<s32>(freeLocationEntry, 0x358) = freeAttribute;
                                    field<s32>(freeLocationEntry, 0x354) = field<s32>(freeAttributeEntry, 0x60);
                                    field<s32>(freeLocationEntry, 0x35C) = field<s32>(freeAttributeEntry, 0x64);
                                }
                            }
                        L301:;
                        }
                        s32 outputRegisterNum = 0;
                        s32 outputRegisterMask = outputRegisterNum;
                        if (!programObj->mGeometryShader) {
                            s32 outputMap4 = vertexEntry->mOutputMap[1];
                            s32 outputMap5 = vertexEntry->mOutputMap[2];
                            s32 outputMap6 = vertexEntry->mOutputMap[3];
                            s32 outputMap = vertexEntry->mOutputMap[4];
                            s32 outputMap2 = vertexEntry->mOutputMap[5];
                            s32 outputMap3 = vertexEntry->mOutputMap[6];
                            outputMapStart[0] = vertexEntry->mOutputMap[0];
                            geometryRegisterBits[0] = outputMap4;
                            geometryRegisterBits[1] = outputMap5;
                            geometryRegisterBits[2] = outputMap6;
                            vertexRegisterBits[0] = outputMap;
                            vertexRegisterBits[1] = outputMap2;
                            vertexRegisterBits[2] = outputMap3;
                            programObj->mOutputAttributeClock = vertexEntry->mOutputAttributeClock;
                        } else {
                            s32* geometryOutputMap = &geometryEntry->mOutputMap[0];
                            if (!geometryEntry->mIsOutputMerged) {
                                s32 p74 = geometryOutputMap[1];
                                s32 p75 = geometryOutputMap[2];
                                s32 p76 = geometryOutputMap[3];
                                s32 p77 = geometryOutputMap[4];
                                s32 p72 = geometryOutputMap[5];
                                s32 p73 = geometryOutputMap[6];
                                outputMapStart[0] = *geometryOutputMap;
                                geometryRegisterBits[0] = p74;
                                geometryRegisterBits[1] = p75;
                                geometryRegisterBits[2] = p76;
                                vertexRegisterBits[0] = p77;
                                vertexRegisterBits[1] = p72;
                                vertexRegisterBits[2] = p73;
                                outputRegisterMask = geometryEntry->mOutputRegisterMask;
                                outputAttributeClock = geometryEntry->mOutputAttributeClock;
                                outputRegisterNum = geometryEntry->mOutputRegisterNum;
                            } else {
                                s32 outputNum = 0;
                                s32 sharedGeometryBits = outputNum;
                                s32 sharedVertexBits = outputNum;
                                s32 geometryOutput = outputNum;
                            L313:;
                                for (;;) {
                                    s32 geometryOutputValue = geometryOutputMap[geometryOutput];
                                    if (geometryOutputValue == 0x1F1F1F1F) break;
                                    s32 vertexOutput = 0;
                                    while (geometryOutputValue != vertexEntry->mOutputMap[vertexOutput]) {
                                        vertexOutput++;
                                        if ((u32)vertexOutput < 7) continue;
                                    L324:;
                                        geometryOutput++;
                                        if ((u32)geometryOutput < 7) goto L313;
                                        goto L327;
                                    }
                                    outputMapStart[outputNum] = geometryOutputValue;
                                    sharedGeometryBits |= lsl(1, geometryOutput);
                                    sharedVertexBits |= lsl(1, vertexOutput);
                                    outputNum++;
                                    goto L324;
                                }
                            L327:;
                                for (s32 restGeometryOutput = 0; (u32)restGeometryOutput < 7; restGeometryOutput++) {
                                    s32 restGeometryValue = geometryOutputMap[restGeometryOutput];
                                    if (restGeometryValue == 0x1F1F1F1F) break;
                                    if ((sharedGeometryBits & lsl(1, restGeometryOutput)) == 0) {
                                        outputMapStart[outputNum] = restGeometryValue;
                                        outputNum++;
                                        if (outputNum == 7) break;
                                    }
                                }
                                s32 restVertexOutput = 0;
                                for (;;) {
                                    s32 outputMap7 = vertexEntry->mOutputMap[restVertexOutput];
                                    if (outputMap7 != 0x1F1F1F1F) {
                                        if ((sharedVertexBits & lsl(1, restVertexOutput)) == 0) {
                                            outputMapStart[outputNum] = outputMap7;
                                            outputNum++;
                                            if (outputNum == 7) break;
                                        }
                                        restVertexOutput++;
                                        if ((u32)restVertexOutput < 7) continue;
                                    }
                                    if ((u32)outputNum > 6) break;
                                    s32 lastOutputSlot = (s32)&outputMapStart[outputNum - 1];
                                    s32 emptyOutputNum = 7 - outputNum;
                                    if ((emptyOutputNum & 1) != 0) {
                                        field<s32>(lastOutputSlot, 0x4) = 0x1F1F1F1F;
                                        lastOutputSlot += 4;
                                    }
                                    s32 emptyPairNum = (u32)emptyOutputNum >> 1;
                                    if (emptyPairNum == 0) break;
                                    for (;;) {
                                        field<s32>(lastOutputSlot, 0x4) = 0x1F1F1F1F;
                                        emptyPairNum--;
                                        field<s32>(lastOutputSlot, 0x8) = 0x1F1F1F1F;
                                        lastOutputSlot += 8;
                                        if (emptyPairNum == 0) goto L34F;
                                    }
                                }
                            L34F:;
                                s32 restMask = geometryEntry->mOutputRegisterMask;
                                outputRegisterNum = outputNum;
                                s32 usedMaskBits = 0;
                                s32 wholeMask = restMask;
                                while (outputNum != 0 && restMask != 0) {
                                    if ((restMask & 1) != 0) outputNum--;
                                    restMask = (u32)restMask >> 1;
                                    usedMaskBits++;
                                }
                                outputRegisterMask = wholeMask & lsl(1, usedMaskBits) - 1;
                                outputAttributeClock = geometryEntry->mOutputAttributeClock | vertexEntry->mOutputAttributeClock;
                            }
                            programObj->mOutputAttributeClock = outputAttributeClock;
                        }
                        memcpy((void*)programObj->mRegisterValues, (void*)sProgramState->mDefaultRegisterValues, 0x2F4);
                        memcpy((void*)programObj->mRegisterMasks, (void*)sProgramState->mDefaultRegisterMasks, 0xBD);
                        __aeabi_memclr(&programObj->mIsReflectionLutDisabled, 0x530);
                        bool* p9 = &programObj->mIsBumpRenormalized;
                        s32 v100 = 3;
                        programObj->mIsReflectionLutDisabled = true;
                        do {
                            field<s32>(p9, 0x4) = -1;
                            v100--;
                            field<s32>(p9, 0x8) = -1;
                            p9 = &p9[8];
                        } while (v100 != 0);
                        programObj->mLightEnvConfig = 0x61;
                        programObj->mSceneAmbient[0] = 0.2f;
                        programObj->mSceneAmbient[1] = 0.2f;
                        programObj->mSceneAmbient[2] = 0.2f;
                        programObj->mSceneAmbient[3] = 1.0f;
                        programObj->mLights[0].mDiffuse[0] = 1.0f;
                        programObj->mLights[0].mSpecular0[0] = 1.0f;
                        programObj->mLights[0].mDiffuse[1] = 1.0f;
                        programObj->mLights[0].mSpecular0[1] = 1.0f;
                        programObj->mLights[0].mDiffuse[2] = 1.0f;
                        programObj->mLights[0].mSpecular0[2] = 1.0f;
                        programObj->mLights[0].mDiffuse[3] = 1.0f;
                        programObj->mLights[0].mSpecular0[3] = 1.0f;
                        f32* lightPositionZ = &programObj->mLights[0].mPosition[2];
                        f32* spotDirectionZ = &programObj->mLights[0].mSpotDirection[2];
                        s32* spotLut = &programObj->mLights[0].mSpotLut;
                        s32* distanceAttenuationLut = &programObj->mLights[0].mDistanceAttenuationLut;
                        f32* distanceAttenuationScale = &programObj->mLights[0].mDistanceAttenuationScale;
                        s32 restLightNum = 8;
                        do {
                            *lightPositionZ = 1.0f;
                            *spotDirectionZ = -1.0f;
                            *spotLut = -1;
                            spotLut = &spotLut[28];
                            *distanceAttenuationLut = -1;
                            distanceAttenuationLut = &distanceAttenuationLut[28];
                            *distanceAttenuationScale = 1.0f;
                            restLightNum--;
                            lightPositionZ = &lightPositionZ[28];
                            spotDirectionZ = &spotDirectionZ[28];
                            distanceAttenuationScale = &distanceAttenuationScale[28];
                        } while (restLightNum != 0);
                        f32* p15 = &programObj->mLights[5].mSpecular0[3];
                        p15[72] = 0.2f;
                        p15[76] = 0.8f;
                        p15[73] = 0.2f;
                        p15[77] = 0.8f;
                        p15[74] = 0.2f;
                        p15[78] = 0.8f;
                        p15[75] = 1.0f;
                        p15[79] = 1.0f;
                        p15[83] = 1.0f;
                        p15[87] = 1.0f;
                        p15[91] = 1.0f;
                        s32* p16 = &programObj->mProcTexSamplers[0];
                        s32 v102 = 3;
                        programObj->mProcTexSamplers[0] = -1;
                        do {
                            p16[1] = -1;
                            v102--;
                            p16[2] = -1;
                            p16 = &p16[2];
                        } while (v102 != 0);
                        p15[100] = 0.5f;
                        programObj->mFragmentOperationMode = 0x6030;
                        p15[111] = 1.0f;
                        programObj->mFogLut = -1;
                        programObj->mIsGasAutoAcc = true;
                        programObj->mGasSamplers[0] = -1;
                        programObj->mGasSamplers[1] = -1;
                        programObj->mGasSamplers[2] = -1;
                        p15[137] = 1.0f;
                        p15[138] = 1.0f;
                        p15[136] = 10.0f;
                        s32 vertexEntryPoint = vertexEntry->mMainOffset | 0x7FFF0000;
                        if (programObj->mRegisterValues[15] != vertexEntryPoint) {
                            programObj->mRegisterValues[15] = vertexEntryPoint;
                            programObj->mRegisterDirtyFlags[0] |= 0x8000;
                        }
                        programObj->mRegisterMasks[15] = 0xF;
                        s32 vertexBools = vertexEntry->mBoolConstants | 0x7FFF0000;
                        if (programObj->mRegisterValues[9] != vertexBools) {
                            programObj->mRegisterValues[9] = vertexBools;
                            programObj->mRegisterDirtyFlags[0] |= 0x200;
                        }
                        programObj->mRegisterMasks[9] = 0xF;
                        s32 vertexInt0 = vertexEntry->mIntConstants[0];
                        if (programObj->mRegisterValues[10] != vertexInt0) {
                            programObj->mRegisterValues[10] = vertexInt0;
                            programObj->mRegisterDirtyFlags[0] |= 0x400;
                        }
                        programObj->mRegisterMasks[10] = 0xF;
                        s32 vertexInt1 = vertexEntry->mIntConstants[1];
                        if (programObj->mRegisterValues[11] != vertexInt1) {
                            programObj->mRegisterValues[11] = vertexInt1;
                            programObj->mRegisterDirtyFlags[0] |= 0x800;
                        }
                        programObj->mRegisterMasks[11] = 0xF;
                        s32 vertexInt2 = vertexEntry->mIntConstants[2];
                        if (programObj->mRegisterValues[12] != vertexInt2) {
                            programObj->mRegisterValues[12] = vertexInt2;
                            programObj->mRegisterDirtyFlags[0] |= 0x1000;
                        }
                        programObj->mRegisterMasks[12] = 0xF;
                        s32 vertexInt3 = vertexEntry->mIntConstants[3];
                        if (programObj->mRegisterValues[13] != vertexInt3) {
                            programObj->mRegisterValues[13] = vertexInt3;
                            programObj->mRegisterDirtyFlags[0] |= 0x2000;
                        }
                        programObj->mRegisterMasks[13] = 0xF;
                        u16 vertexOutputMask = vertexEntry->mOutputRegisterMask;
                        if (programObj->mRegisterValues[16] != vertexOutputMask) {
                            programObj->mRegisterValues[16] = vertexOutputMask;
                            programObj->mRegisterDirtyFlags[0] |= 0x10000;
                        }
                        programObj->mRegisterMasks[16] = 0xF;
                        s32 registerValues = programObj->mRegisterValues[14];
                        s32 lastVertexInput = (u8)(vertexEntry->mInputRegisterNum - 1);
                        if ((u8)registerValues != lastVertexInput) {
                            programObj->mRegisterValues[14] = registerValues & ~0xFF | lastVertexInput;
                            programObj->mRegisterDirtyFlags[0] |= 0x4000;
                        }
                        programObj->mRegisterMasks[14] |= 1;
                        if (!programObj->mGeometryShader) {
                            s32 outputRegisterNum2 = vertexEntry->mOutputRegisterNum;
                            if (programObj->mRegisterValues[25] != outputRegisterNum2) {
                                programObj->mRegisterValues[25] = outputRegisterNum2;
                                programObj->mRegisterDirtyFlags[0] |= 0x2000000;
                            }
                            s32 vertexMapIndex = 0;
                            programObj->mRegisterMasks[25] = 0xF;
                            do {
                                s32 v107 = (s32)((u8*)programObj + vertexMapIndex * 4);
                                s32 vertexMapValue = outputMapStart[vertexMapIndex];
                                if (field<s32>(v107, 0x51C) != vertexMapValue) {
                                    field<s32>(v107, 0x51C) = vertexMapValue;
                                    s32 v108 = (s32)((u8*)programObj + ((u32)(vertexMapIndex + 0x1A) >> 5) * 4);
                                    field<s32>(v108, 0x7A8) = field<s32>(v108, 0x7A8) | lsl(1, vertexMapIndex + 0x1A & 0x1F);
                                }
                                s32 v109 = (s32)((u8*)programObj + vertexMapIndex);
                                vertexMapIndex++;
                                field<u8>(v109, 0x410) = 0xF;
                            } while ((u32)vertexMapIndex < 7);
                            s32 outputAttributeClock2 = programObj->mOutputAttributeClock;
                            s32 v110 = programObj->mRegisterValues[40];
                            if (v110 != outputAttributeClock2) {
                                programObj->mRegisterValues[40] = outputAttributeClock2;
                                programObj->mRegisterDirtyFlags[1] |= 0x100;
                            }
                            programObj->mRegisterMasks[40] = 0xF;
                            s32 registerValues2 = programObj->mRegisterValues[38];
                            s32 v111 = outputAttributeClock2 & 0x10700;
                            s32 v112 = v111 == 0 ? 0 : 1;
                            if (registerValues2 != v112) {
                                if (v111 != 0) v111 = 1;
                                programObj->mRegisterValues[38] = v111;
                                programObj->mRegisterDirtyFlags[1] |= 64;
                            }
                            programObj->mRegisterMasks[38] = 0xF;
                            s32 registerValues3 = programObj->mRegisterValues[0];
                            if ((registerValues3 & (s32)0xFF000000) != 0) {
                                programObj->mRegisterValues[0] = registerValues3 & 0xFFFFFF;
                                programObj->mRegisterDirtyFlags[0] |= 1;
                            }
                            programObj->mRegisterMasks[0] |= 8;
                            if (programObj->mRegisterValues[18] != 0) {
                                programObj->mRegisterValues[18] = 0;
                                programObj->mRegisterDirtyFlags[0] |= 0x40000;
                            }
                            programObj->mRegisterMasks[18] = 0xF;
                            s32 registerValues4 = programObj->mRegisterValues[14];
                            if ((registerValues4 & (s32)0xFF00FF00) != (s32)(s32)0xA0000000) {
                                programObj->mRegisterValues[14] = registerValues4 & 0xFF00FF | (s32)0xA0000000;
                                programObj->mRegisterDirtyFlags[0] |= 0x4000;
                            }
                            programObj->mRegisterMasks[14] |= 0xA;
                            s32 lastVertexOutput = vertexEntry->mOutputRegisterNum - 1;
                            if (programObj->mRegisterValues[21] != lastVertexOutput) {
                                programObj->mRegisterValues[21] = lastVertexOutput;
                                programObj->mRegisterDirtyFlags[0] |= 0x200000;
                            }
                            programObj->mRegisterMasks[21] = 0xF;
                            s32 registerValues5 = programObj->mRegisterValues[22];
                            s32 v114 = (u8)(vertexEntry->mOutputRegisterNum - 1);
                            if ((u8)registerValues5 != v114) {
                                programObj->mRegisterValues[22] = v114 | registerValues5 & ~0xFF;
                                programObj->mRegisterDirtyFlags[0] |= 0x400000;
                            }
                            programObj->mRegisterMasks[22] |= 1;
                            s32 v115 = vertexEntry->mOutputRegisterNum - 1;
                            if (programObj->mRegisterValues[17] != v115) {
                                programObj->mRegisterValues[17] = v115;
                                programObj->mRegisterDirtyFlags[0] |= 0x20000;
                            }
                            programObj->mRegisterMasks[17] = 0xF;
                            s32 v116 = vertexEntry->mInputRegisterNum - 1;
                            if (programObj->mRegisterValues[20] != v116) {
                                programObj->mRegisterValues[20] = v116;
                                programObj->mRegisterDirtyFlags[0] |= 0x100000;
                            }
                            programObj->mRegisterMasks[20] = 0xF;
                        } else {
                            s32 registerValues6 = programObj->mRegisterValues[6];
                            s32 v117 = (u8)(vertexEntry->mOutputRegisterNum - 1);
                            if ((u8)registerValues6 != v117) {
                                programObj->mRegisterValues[6] = v117 | registerValues6 & ~0xFF;
                                programObj->mRegisterDirtyFlags[0] |= 64;
                            }
                            programObj->mRegisterMasks[6] |= 1;
                            s32 geometryEntryPoint = geometryEntry->mMainOffset | 0x7FFF0000;
                            if (programObj->mRegisterValues[7] != geometryEntryPoint) {
                                programObj->mRegisterValues[7] = geometryEntryPoint;
                                programObj->mRegisterDirtyFlags[0] |= 128;
                            }
                            programObj->mRegisterMasks[7] = 0xF;
                            s32 geometryBools = geometryEntry->mBoolConstants | 0x7FFF0000;
                            if (programObj->mRegisterValues[1] != geometryBools) {
                                programObj->mRegisterValues[1] = geometryBools;
                                programObj->mRegisterDirtyFlags[0] |= 2;
                            }
                            programObj->mRegisterMasks[1] = 0xF;
                            s32 geometryInt0 = geometryEntry->mIntConstants[0];
                            if (programObj->mRegisterValues[2] != geometryInt0) {
                                programObj->mRegisterValues[2] = geometryInt0;
                                programObj->mRegisterDirtyFlags[0] |= 4;
                            }
                            programObj->mRegisterMasks[2] = 0xF;
                            s32 geometryInt1 = geometryEntry->mIntConstants[1];
                            if (programObj->mRegisterValues[3] != geometryInt1) {
                                programObj->mRegisterValues[3] = geometryInt1;
                                programObj->mRegisterDirtyFlags[0] |= 8;
                            }
                            programObj->mRegisterMasks[3] = 0xF;
                            s32 geometryInt2 = geometryEntry->mIntConstants[2];
                            if (programObj->mRegisterValues[4] != geometryInt2) {
                                programObj->mRegisterValues[4] = geometryInt2;
                                programObj->mRegisterDirtyFlags[0] |= 16;
                            }
                            programObj->mRegisterMasks[4] = 0xF;
                            s32 geometryInt3 = geometryEntry->mIntConstants[3];
                            if (programObj->mRegisterValues[5] != geometryInt3) {
                                programObj->mRegisterValues[5] = geometryInt3;
                                programObj->mRegisterDirtyFlags[0] |= 32;
                            }
                            programObj->mRegisterMasks[5] = 0xF;
                            if (programObj->mRegisterValues[8] != outputRegisterMask) {
                                programObj->mRegisterValues[8] = outputRegisterMask;
                                programObj->mRegisterDirtyFlags[0] |= 0x100;
                            }
                            programObj->mRegisterMasks[8] = 0xF;
                            if (programObj->mRegisterValues[25] != outputRegisterNum) {
                                programObj->mRegisterValues[25] = outputRegisterNum;
                                programObj->mRegisterDirtyFlags[0] |= 0x2000000;
                            }
                            s32 geometryMapIndex = 0;
                            programObj->mRegisterMasks[25] = 0xF;
                            do {
                                s32 v121 = (s32)((u8*)programObj + geometryMapIndex * 4);
                                s32 geometryMapValue = outputMapStart[geometryMapIndex];
                                if (field<s32>(v121, 0x51C) != geometryMapValue) {
                                    field<s32>(v121, 0x51C) = geometryMapValue;
                                    s32 v122 = (s32)((u8*)programObj + ((u32)(geometryMapIndex + 0x1A) >> 5) * 4);
                                    field<s32>(v122, 0x7A8) = field<s32>(v122, 0x7A8) | lsl(1, geometryMapIndex + 0x1A & 0x1F);
                                }
                                s32 v123 = (s32)((u8*)programObj + geometryMapIndex);
                                geometryMapIndex++;
                                field<u8>(v123, 0x410) = 0xF;
                            } while ((u32)geometryMapIndex < 7);
                            s32 outputAttributeClock3 = programObj->mOutputAttributeClock;
                            s32 v124 = programObj->mRegisterValues[40];
                            if (v124 != outputAttributeClock3) {
                                programObj->mRegisterValues[40] = outputAttributeClock3;
                                programObj->mRegisterDirtyFlags[1] |= 0x100;
                            }
                            programObj->mRegisterMasks[40] = 0xF;
                            s32 registerValues7 = programObj->mRegisterValues[38];
                            s32 v125 = outputAttributeClock3 & 0x10700;
                            s32 v126 = v125 == 0 ? 0 : 1;
                            if (registerValues7 != v126) {
                                if (v125 != 0) v125 = 1;
                                programObj->mRegisterValues[38] = v125;
                                programObj->mRegisterDirtyFlags[1] |= 64;
                            }
                            programObj->mRegisterMasks[38] = 0xF;
                            u8 geometryShaderMode = geometryEntry->mGeometryShaderMode;
                            if (geometryShaderMode == 0) {
                                s32 registerValues8 = programObj->mRegisterValues[0];
                                if ((registerValues8 & (s32)0xFF000000) != 0) {
                                    programObj->mRegisterValues[0] = registerValues8 & 0xFFFFFF;
                                    programObj->mRegisterDirtyFlags[0] |= 1;
                                }
                                programObj->mRegisterMasks[0] |= 8;
                                if (programObj->mRegisterValues[18] != 0) {
                                    programObj->mRegisterValues[18] = 0;
                                    programObj->mRegisterDirtyFlags[0] |= 0x40000;
                                }
                                programObj->mRegisterMasks[18] = 0xF;
                                s32 registerValues9 = programObj->mRegisterValues[6];
                                if ((registerValues9 & (s32)0xFF00FF00) != 0x8000000) {
                                    programObj->mRegisterValues[6] = registerValues9 & 0xFF00FF | 0x8000000;
                                    programObj->mRegisterDirtyFlags[0] |= 64;
                                }
                            } else {
                                if (geometryShaderMode == 1) {
                                    s32 registerValues10 = programObj->mRegisterValues[0];
                                    if ((registerValues10 & (s32)0xFF000000) != (s32)(s32)0x80000000) {
                                        programObj->mRegisterValues[0] = registerValues10 & 0xFFFFFF | (s32)0x80000000;
                                        programObj->mRegisterDirtyFlags[0] |= 1;
                                    }
                                    programObj->mRegisterMasks[0] |= 8;
                                    if (programObj->mRegisterValues[18] != 1) {
                                        programObj->mRegisterValues[18] = 1;
                                        programObj->mRegisterDirtyFlags[0] |= 0x40000;
                                    }
                                    programObj->mRegisterMasks[18] = 0xF;
                                    s32 registerValues11 = programObj->mRegisterValues[6];
                                    if ((registerValues11 & (s32)0xFF00FF00) != 0x8000100) {
                                        programObj->mRegisterValues[6] = registerValues11 & 0xFF00FF | 0x8000100;
                                        programObj->mRegisterDirtyFlags[0] |= 64;
                                    }
                                    programObj->mRegisterMasks[6] |= 0xA;
                                    s32 lastSubdivisionVertex = geometryEntry->mSubdivisionVertexNum - 1;
                                    if (programObj->mRegisterValues[19] != lastSubdivisionVertex) {
                                        programObj->mRegisterValues[19] = lastSubdivisionVertex;
                                        programObj->mRegisterDirtyFlags[0] |= 0x80000;
                                    }
                                    programObj->mRegisterMasks[19] = 0xF;
                                    goto L53C;
                                }
                                if (geometryShaderMode != 2) goto L53C;
                                s32 registerValues12 = programObj->mRegisterValues[0];
                                if ((registerValues12 & (s32)0xFF000000) != 0) {
                                    programObj->mRegisterValues[0] = registerValues12 & 0xFFFFFF;
                                    programObj->mRegisterDirtyFlags[0] |= 1;
                                }
                                programObj->mRegisterMasks[0] |= 8;
                                s32 fixedPrimitiveConfig = (vertexEntry->mOutputRegisterNum << 0xC) - 0x1000 | (geometryEntry->mFixedPrimitiveVertexNum << 8) - 0x100 | geometryEntry->mFixedPrimitiveRegister << 16 | 0x1000002;
                                if (fixedPrimitiveConfig != programObj->mRegisterValues[18]) {
                                    programObj->mRegisterValues[18] = fixedPrimitiveConfig;
                                    programObj->mRegisterDirtyFlags[0] |= 0x40000;
                                }
                                programObj->mRegisterMasks[18] = 0xF;
                                s32 registerValues13 = programObj->mRegisterValues[6];
                                if ((registerValues13 & (s32)0xFF00FF00) != 0x8000100) {
                                    programObj->mRegisterValues[6] = registerValues13 & 0xFF00FF | 0x8000100;
                                    programObj->mRegisterDirtyFlags[0] |= 64;
                                }
                            }
                            programObj->mRegisterMasks[6] |= 0xA;
                        L53C:;
                            s32 v129 = vertexEntry->mOutputRegisterNum - 1;
                            if (programObj->mRegisterValues[21] != v129) {
                                programObj->mRegisterValues[21] = v129;
                                programObj->mRegisterDirtyFlags[0] |= 0x200000;
                            }
                            programObj->mRegisterMasks[21] = 0xF;
                            s32 registerValues14 = programObj->mRegisterValues[22];
                            s32 v130 = (u8)(outputRegisterNum - 1);
                            if ((u8)registerValues14 != v130) {
                                programObj->mRegisterValues[22] = registerValues14 & ~0xFF | v130;
                                programObj->mRegisterDirtyFlags[0] |= 0x400000;
                            }
                            programObj->mRegisterMasks[22] |= 1;
                            s32 v131 = vertexEntry->mOutputRegisterNum - 1;
                            if (programObj->mRegisterValues[17] != v131) {
                                programObj->mRegisterValues[17] = v131;
                                programObj->mRegisterDirtyFlags[0] |= 0x20000;
                            }
                            programObj->mRegisterMasks[17] = 0xF;
                            s32 v132 = vertexEntry->mInputRegisterNum - 1;
                            if (programObj->mRegisterValues[20] != v132) {
                                programObj->mRegisterValues[20] = v132;
                                programObj->mRegisterDirtyFlags[0] |= 0x100000;
                            }
                            programObj->mRegisterMasks[20] = 0xF;
                            s32 registerValues15 = programObj->mRegisterValues[14];
                            if ((registerValues15 & (s32)0xFF00FF00) != (s32)(s32)0xA0000000) {
                                programObj->mRegisterValues[14] = registerValues15 & 0xFF00FF | (s32)0xA0000000;
                                programObj->mRegisterDirtyFlags[0] |= 0x4000;
                            }
                            programObj->mRegisterMasks[14] |= 0xA;
                        }
                        programObj->mIsLinked = true;
                        programObj->mIsShaderChanged = programObj->mIsAttachmentChanged;
                        programObj->mIsAttachmentChanged = false;
                        nngx::Shader* geometryShader2 = programObj->mGeometryShader;
                        if (!geometryShader2) {
                            programObj->mHasGeometryShader = false;
                        } else {
                            programObj->mHasGeometryShader = true;
                            programObj->mGeometryEntry = geometryShader2->mEntryIndex;
                        }
                        nngx::Shader* vertexShader2 = programObj->mVertexShader;
                        programObj->mVertexEntry = vertexShader2->mEntryIndex;
                        if (sProgramState->mCurrentProgram == programObj) {
                            nngx::ContextState* context = sContextState;
                            s32 dirtyFlags = context->mDirtyFlags;
                            s32 v133 = 3;
                            if (programObj->mShaderBinary != vertexShader2->mBinary) {
                                dirtyFlags |= 0x100000;
                                context->mDirtyFlags = dirtyFlags;
                            }
                            context->mDirtyFlags = dirtyFlags | 0x1E08000;
                            programObj->mVertexUniformDirtyBits[0] = -1;
                            programObj->mVertexUniformDirtyBits[1] = -1;
                            programObj->mVertexUniformDirtyBits[2] = -1;
                            s32* p17 = &programObj->mRegisterValues[188];
                            if (programObj->mGeometryShader) {
                                programObj->mGeometryUniformDirtyBits[0] = -1;
                                programObj->mGeometryUniformDirtyBits[1] = -1;
                                programObj->mGeometryUniformDirtyBits[2] = -1;
                            }
                            do {
                                p17[1] = -1;
                                v133--;
                                p17[2] = -1;
                                p17 = &p17[2];
                            } while (v133 != 0);
                            s32 newDirtyFlags = context->mDirtyFlags | 0x200013C;
                            context->mDirtyFlags = newDirtyFlags;
                            if (context->mTextureSamplerTypes[0] != programObj->mTextureSamplerTypes[0]) {
                                context->mIsTexture2DEnabled[0] = false;
                                context->mIsTextureCubeEnabled[0] = false;
                                context->mDirtyFlags = newDirtyFlags | 0x400;
                                context->mTextureSamplerTypes[0] = 0;
                            }
                            if (context->mTextureSamplerTypes[1] != programObj->mTextureSamplerTypes[1]) {
                                context->mIsTexture2DEnabled[1] = false;
                                context->mTextureSamplerTypes[1] = 0;
                                context->mDirtyFlags |= 0x800;
                            }
                            if (context->mTextureSamplerTypes[2] != programObj->mTextureSamplerTypes[2]) {
                                context->mIsTexture2DEnabled[2] = false;
                                context->mTextureSamplerTypes[2] = 0;
                                context->mDirtyFlags |= 0x1000;
                            }
                            programObj->mIsShaderChanged = false;
                            context->mHasGeometryShader = programObj->mHasGeometryShader;
                        }
                        programObj->mShaderBinary = programObj->mVertexShader->mBinary;
                        return;
                    }
                L13E:;
                    s32 failedGeometryValues = field<s32>(geometryUniforms, 0x0);
                    if (failedGeometryValues != 0) {
                        void* sNngxDeallocator5 = sNngxDeallocator;
                        if (sNngxDeallocator5) ((void (*)(s32, s32, s32, s32))sNngxDeallocator5)(0x10000, 0x100, 0, failedGeometryValues);
                    }
                    s32 failedVertexValues = field<s32>(vertexUniforms, 0x0);
                    if (failedVertexValues != 0) {
                        void* sNngxDeallocator6 = sNngxDeallocator;
                        if (sNngxDeallocator6) ((void (*)(s32, s32, s32, s32))sNngxDeallocator6)(0x10000, 0x100, 0, failedVertexValues);
                    }
                }
            }
        }
    }
}
