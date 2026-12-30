#include "Library/Nw/MaterialShaderParameter.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/FragmentShaderSetup.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResTextureCombiner.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Nw/TextureMatrixMode.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The matrix as the modeling program that the material comes from calculates it.
void nw::gfx::calcTextureMatrix(sead::Matrix44f* out, TextureMatrixMode mode, f32 scaleS, f32 scaleT, f32 rotate, f32 translateS, f32 translateT)
{
    f32 sinOut3;
    f32 cosOut3;
    f32 sinOut2;
    f32 cosOut2;
    f32 sinOut;
    f32 cosOut;
    f32 angleIndex = rotate * 40.743664f;
    if (mode == cTextureMatrixMode_Maya) {
        nw::math::SinCosFIdx(&sinOut, &cosOut, angleIndex);
        f32 cosOut4 = cosOut;
        out->m[0] = scaleS * cosOut4;
        f32 sinOut4 = sinOut;
        out->m[5] = scaleT * cosOut4;
        out->m[14] = 0.0f;
        out->m[15] = 1.0f;
        out->m[13] = 0.0f;
        out->m[12] = 0.0f;
        out->m[11] = 0.0f;
        out->m[9] = 0.0f;
        out->m[8] = 0.0f;
        out->m[6] = 0.0f;
        out->m[2] = 0.0f;
        out->m[10] = 1.0f;
        out->m[1] = -(scaleS * sinOut4);
        out->m[4] = scaleT * sinOut4;
        out->m[3] = (sinOut4 * 0.5f - cosOut4 * 0.5f + 0.5f - translateS) * scaleS;
        out->m[7] = (sinOut4 * -0.5f - cosOut4 * 0.5f + 0.5f - translateT) * scaleT;
    } else if (mode == cTextureMatrixMode_Softimage) {
        nw::math::SinCosFIdx(&sinOut2, &cosOut2, angleIndex);
        f32 softimageCos = cosOut2;
        out->m[0] = scaleS * softimageCos;
        f32 softimageSin = sinOut2;
        out->m[5] = scaleT * softimageCos;
        out->m[14] = 0.0f;
        out->m[15] = 1.0f;
        out->m[13] = 0.0f;
        out->m[12] = 0.0f;
        out->m[11] = 0.0f;
        out->m[9] = 0.0f;
        out->m[8] = 0.0f;
        out->m[6] = 0.0f;
        out->m[2] = 0.0f;
        out->m[10] = 1.0f;
        out->m[1] = scaleS * softimageSin;
        out->m[4] = -(scaleT * softimageSin);
        out->m[3] = (-(softimageCos * translateS) - softimageSin * translateT) * scaleS;
        out->m[7] = (softimageSin * translateS - softimageCos * translateT) * scaleT;
    } else if (mode == cTextureMatrixMode_3dsMax) {
        nw::math::SinCosFIdx(&sinOut3, &cosOut3, angleIndex);
        f32 maxSin = sinOut3;
        f32 maxCos = cosOut3;
        out->m[14] = 0.0f;
        out->m[15] = 1.0f;
        out->m[13] = 0.0f;
        f32 shiftS = -translateS - 0.5f;
        f32 shiftT = translateT - 0.5f;
        out->m[12] = 0.0f;
        out->m[11] = 0.0f;
        out->m[9] = 0.0f;
        out->m[8] = 0.0f;
        out->m[6] = 0.0f;
        out->m[2] = 0.0f;
        out->m[10] = 1.0f;
        out->m[1] = -(scaleS * maxSin);
        out->m[0] = scaleS * maxCos;
        out->m[4] = scaleT * maxSin;
        out->m[5] = scaleT * maxCos;
        out->m[3] = scaleS * maxCos * shiftS - scaleS * maxSin * shiftT + 0.5f;
        out->m[7] = scaleT * maxSin * shiftS + scaleT * maxCos * shiftT + 0.5f;
    } else {
        if ((sIdentityMtx44Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx44Guard)) {
            sIdentityMtx44.m[0] = 1.0f;
            sIdentityMtx44.m[1] = 0.0f;
            sIdentityMtx44.m[2] = 0.0f;
            sIdentityMtx44.m[3] = 0.0f;
            sIdentityMtx44.m[4] = 0.0f;
            sIdentityMtx44.m[5] = 1.0f;
            sIdentityMtx44.m[6] = 0.0f;
            sIdentityMtx44.m[7] = 0.0f;
            sIdentityMtx44.m[8] = 0.0f;
            sIdentityMtx44.m[9] = 0.0f;
            sIdentityMtx44.m[10] = 1.0f;
            sIdentityMtx44.m[11] = 0.0f;
            sIdentityMtx44.m[12] = 0.0f;
            sIdentityMtx44.m[13] = 0.0f;
            sIdentityMtx44.m[14] = 0.0f;
            sIdentityMtx44.m[15] = 1.0f;
        }
        nn::math::MTX44Copy(out, &sIdentityMtx44);
    }
}

// The material's own values, then the program's defaults for the symbols that the material says nothing about.
void nw::gfx::sendMaterialShaderParameters(nw::gfx::ShaderContext* shaderContext, nw::gfx::ResShaderProgram* shaderProgram, nw::gfx::ResMaterialData* material)
{
    s32 isParameterSet[16];
    u32* nextCommand;
    field<s32>(isParameterSet, 0x0) = 0;
    field<s32>(isParameterSet, 0x4) = 0;
    field<s32>(isParameterSet, 0x8) = 0;
    field<s32>(isParameterSet, 0xC) = 0;
    field<s32>(isParameterSet, 0x10) = 0;
    field<s32>(isParameterSet, 0x14) = 0;
    field<s32>(isParameterSet, 0x18) = 0;
    field<s32>(isParameterSet, 0x1C) = 0;
    field<s32>(isParameterSet, 0x20) = 0;
    field<s32>(isParameterSet, 0x24) = 0;
    field<s32>(isParameterSet, 0x28) = 0;
    field<s32>(isParameterSet, 0x2C) = 0;
    field<s32>(isParameterSet, 0x30) = 0;
    field<s32>(isParameterSet, 0x34) = 0;
    field<s32>(isParameterSet, 0x38) = 0;
    field<s32>(isParameterSet, 0x3C) = 0;
    s32 symbolsOffset = shaderProgram->mSymbolsOffset;
    s32 symbolNum = shaderProgram->mSymbolNum;
    s32 shaderParametersOffset = material->mShaderParametersOffset;
    s32 symbols = (s32)(symbolsOffset != 0 ? (u8*)shaderProgram + symbolsOffset + 0x18 : NULL);
    s32* parameters = &material->mShaderParametersOffset;
    if (shaderParametersOffset != 0) parameters = (s32*)((u8*)parameters + shaderParametersOffset);
    s32 shaderParameterNum = material->mShaderParameterNum;
    if (shaderParametersOffset == 0) parameters = NULL;
    s32* parametersEnd = &parameters[shaderParameterNum];
    u32** item = (u32**)material->mShaderParametersOffset;
    s32 parameterEntry = (s32)(item ? (u8*)item + (s32)material + 0x294 : NULL);
    while ((u32)parameterEntry != (u32)(s32)parametersEnd) {
        s32 v3 = field<s32>(parameterEntry, 0x0);
        item = v3 != 0 ? (u32**)(v3 + parameterEntry) : NULL;
        u32* symbolIndex = item[1];
        if ((s32)symbolIndex >= 0 && symbolNum > (s32)symbolIndex) {
            s32 symbolEntry = symbols + ((s32)symbolIndex << 2);
            s32 v5 = field<s32>(symbolEntry, 0x0);
            item = v5 != 0 ? (u32**)(symbolEntry + v5) : NULL;
            if (field<u8>(item, 0x4) != 0) {
                u32* registerIndex = item[2];
                if ((s32)registerIndex >= 0) {
                    s32 v6 = field<s32>(parameterEntry, 0x0);
                    if (field<u8>(item, 0x5) == 0) {
                        s32 vertexParameter = v6 != 0 ? v6 + parameterEntry : 0;
                        s32 vertexType = field<s32>(vertexParameter, 0x8);
                        item = (u32**)(vertexParameter + 8);
                        if ((u8)vertexType == 0) {
                            u32 vertexBoolConstants = shaderContext->mVertexBoolConstants;
                            item = item[1] ? (u32**)(vertexBoolConstants | lsl(1, (s32)registerIndex)) : (u32**)(vertexBoolConstants & ~lsl(1, (s32)registerIndex));
                            shaderContext->mVertexBoolConstants = (s32)item;
                            goto LB6;
                        }
                        if ((u8)vertexType == 1) {
                            u32* sCommandPointer2 = sCommandPointer;
                            *sCommandPointer2 = (s32)&registerIndex[-536870912];
                            sCommandPointer2[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x1((f32*)&sCommandPointer2[2], (f32*)&item[1]);
                            item = &sCommandPointer;
                            nextCommand = &(*item)[6];
                        } else if ((u8)vertexType == 2) {
                            u32* sCommandPointer3 = sCommandPointer;
                            *sCommandPointer3 = (s32)&registerIndex[-536870912];
                            sCommandPointer3[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x2((f32*)&sCommandPointer3[2], (f32*)&item[1]);
                            item = &sCommandPointer;
                            nextCommand = &(*item)[6];
                        } else if ((u8)vertexType == 3) {
                            u32* sCommandPointer4 = sCommandPointer;
                            *sCommandPointer4 = (s32)&registerIndex[-536870912];
                            sCommandPointer4[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x3((f32*)&sCommandPointer4[2], (f32*)&item[1]);
                            item = &sCommandPointer;
                            nextCommand = &(*item)[6];
                        } else {
                            if ((u8)vertexType != 4) goto LB6;
                            u32* sCommandPointer5 = sCommandPointer;
                            *sCommandPointer5 = (s32)&registerIndex[-536870912];
                            sCommandPointer5[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x4((f32*)&sCommandPointer5[2], (f32*)&item[1]);
                            item = &sCommandPointer;
                            nextCommand = &(*item)[6];
                        }
                    } else {
                        s32 geometryParameter = v6 != 0 ? v6 + parameterEntry : 0;
                        s32 geometryType = field<s32>(geometryParameter, 0x8);
                        if ((u8)geometryType == 0) {
                            u32 geometryBoolConstants = shaderContext->mGeometryBoolConstants;
                            item = field<s32>(geometryParameter, 0xC) != 0 ? (u32**)(geometryBoolConstants | lsl(1, (s32)registerIndex)) : (u32**)(geometryBoolConstants & ~lsl(1, (s32)registerIndex));
                            shaderContext->mGeometryBoolConstants = (s32)item;
                            goto LB6;
                        }
                        item = (u32**)(u8)geometryType;
                        if ((u32)(s32)item == (u32)1) {
                            u32* sCommandPointer6 = sCommandPointer;
                            sCommandPointer6[1] = (s32)(s32)0x804F0290;
                            *sCommandPointer6 = (s32)&registerIndex[-536870912];
                            nw::gfx::writeUniform1x1((f32*)&sCommandPointer6[2], (f32*)(geometryParameter + 0xC));
                            nextCommand = &sCommandPointer[6];
                            item = &sCommandPointer;
                        } else if ((u32)(s32)item == (u32)2) {
                            u32* sCommandPointer7 = sCommandPointer;
                            sCommandPointer7[1] = (s32)(s32)0x804F0290;
                            *sCommandPointer7 = (s32)&registerIndex[-536870912];
                            nw::gfx::writeUniform1x2((f32*)&sCommandPointer7[2], (f32*)(geometryParameter + 0xC));
                            nextCommand = &sCommandPointer[6];
                            item = &sCommandPointer;
                        } else if ((u32)(s32)item == (u32)3) {
                            u32* sCommandPointer8 = sCommandPointer;
                            sCommandPointer8[1] = (s32)(s32)0x804F0290;
                            *sCommandPointer8 = (s32)&registerIndex[-536870912];
                            nw::gfx::writeUniform1x3((f32*)&sCommandPointer8[2], (f32*)(geometryParameter + 0xC));
                            nextCommand = &sCommandPointer[6];
                            item = &sCommandPointer;
                        } else {
                            if ((u32)(s32)item != (u32)4) goto LB6;
                            u32* sCommandPointer9 = sCommandPointer;
                            sCommandPointer9[1] = (s32)(s32)0x804F0290;
                            *sCommandPointer9 = (s32)&registerIndex[-536870912];
                            nw::gfx::writeUniform1x4((f32*)&sCommandPointer9[2], (f32*)(geometryParameter + 0xC));
                            nextCommand = &sCommandPointer[6];
                            item = &sCommandPointer;
                        }
                    }
                    *item = nextCommand;
                }
            }
        LB6:;
            field<u8>(symbolIndex, (s32)isParameterSet) = 1;
        }
        parameterEntry += 4;
    }
    for (s32 i = 0; i < symbolNum; i++) {
        item = (u32**)field<u8>(isParameterSet, i);
        if (!item) {
            s32 defaultSymbolEntry = symbols + (i << 2);
            s32 v18 = field<s32>(defaultSymbolEntry, 0x0);
            item = v18 != 0 ? (u32**)(defaultSymbolEntry + v18) : NULL;
            if (field<u8>(item, 0x4) != 0) {
                u32* defaultRegister = item[2];
                if ((s32)defaultRegister >= 0) {
                    u8 isGeometry = field<u8>(item, 0x5);
                    u32* defaultType = item[3];
                    item = &item[3];
                    if (isGeometry == 0) {
                        if ((u8)(s32)defaultType == 0) {
                            u32 vertexBoolConstants2 = shaderContext->mVertexBoolConstants;
                            s32 v20 = item[1] ? (s32)(lsl(1, (s32)defaultRegister) | vertexBoolConstants2) : (s32)(vertexBoolConstants2 & ~lsl(1, (s32)defaultRegister));
                            item = (u32**)shaderContext;
                            item[5] = (u32*)v20;
                        } else if ((u8)(s32)defaultType == 1) {
                            u32* sCommandPointer10 = sCommandPointer;
                            *sCommandPointer10 = (s32)&defaultRegister[-536870912];
                            sCommandPointer10[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x1((f32*)&sCommandPointer10[2], (f32*)&item[1]);
                            item = (u32**)&sCommandPointer[6];
                            sCommandPointer = (u32*)item;
                        } else if ((u8)(s32)defaultType == 2) {
                            u32* sCommandPointer11 = sCommandPointer;
                            *sCommandPointer11 = (s32)&defaultRegister[-536870912];
                            sCommandPointer11[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x2((f32*)&sCommandPointer11[2], (f32*)&item[1]);
                            item = (u32**)&sCommandPointer[6];
                            sCommandPointer = (u32*)item;
                        } else if ((u8)(s32)defaultType == 3) {
                            u32* sCommandPointer12 = sCommandPointer;
                            *sCommandPointer12 = (s32)&defaultRegister[-536870912];
                            sCommandPointer12[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x3((f32*)&sCommandPointer12[2], (f32*)&item[1]);
                            item = (u32**)&sCommandPointer[6];
                            sCommandPointer = (u32*)item;
                        } else if ((u8)(s32)defaultType == 4) {
                            u32* sCommandPointer13 = sCommandPointer;
                            *sCommandPointer13 = (s32)&defaultRegister[-536870912];
                            sCommandPointer13[1] = (s32)(s32)0x804F02C0;
                            nw::gfx::writeUniform1x4((f32*)&sCommandPointer13[2], (f32*)&item[1]);
                            item = (u32**)&sCommandPointer[6];
                            sCommandPointer = (u32*)item;
                        }
                    } else if ((u8)(s32)defaultType == 0) {
                        u32 geometryBoolConstants2 = shaderContext->mGeometryBoolConstants;
                        s32 v24 = item[1] ? (s32)(lsl(1, (s32)defaultRegister) | geometryBoolConstants2) : (s32)(geometryBoolConstants2 & ~lsl(1, (s32)defaultRegister));
                        item = (u32**)shaderContext;
                        item[11] = (u32*)v24;
                    } else if ((u8)(s32)defaultType == 1) {
                        u32* sCommandPointer14 = sCommandPointer;
                        *sCommandPointer14 = (s32)&defaultRegister[-536870912];
                        sCommandPointer14[1] = (s32)(s32)0x804F0290;
                        nw::gfx::writeUniform1x1((f32*)&sCommandPointer14[2], (f32*)&item[1]);
                        item = (u32**)&sCommandPointer[6];
                        sCommandPointer = (u32*)item;
                    } else if ((u8)(s32)defaultType == 2) {
                        u32* sCommandPointer15 = sCommandPointer;
                        *sCommandPointer15 = (s32)&defaultRegister[-536870912];
                        sCommandPointer15[1] = (s32)(s32)0x804F0290;
                        nw::gfx::writeUniform1x2((f32*)&sCommandPointer15[2], (f32*)&item[1]);
                        item = (u32**)&sCommandPointer[6];
                        sCommandPointer = (u32*)item;
                    } else if ((u8)(s32)defaultType == 3) {
                        u32* sCommandPointer16 = sCommandPointer;
                        *sCommandPointer16 = (s32)&defaultRegister[-536870912];
                        sCommandPointer16[1] = (s32)(s32)0x804F0290;
                        nw::gfx::writeUniform1x3((f32*)&sCommandPointer16[2], (f32*)&item[1]);
                        item = (u32**)&sCommandPointer[6];
                        sCommandPointer = (u32*)item;
                    } else if ((u8)(s32)defaultType == 4) {
                        u32* sCommandPointer17 = sCommandPointer;
                        *sCommandPointer17 = (s32)&defaultRegister[-536870912];
                        sCommandPointer17[1] = (s32)(s32)0x804F0290;
                        nw::gfx::writeUniform1x4((f32*)&sCommandPointer17[2], (f32*)&item[1]);
                        item = (u32**)&sCommandPointer[6];
                        sCommandPointer = (u32*)item;
                    }
                }
            }
        }
    }
}

// With isUseLightColor the stages with the sixth constant color are left out, for a light gives that one.
void nw::gfx::sendTextureCombiners(nw::gfx::ResFragmentShader* fragmentShader, nw::gfx::ResMaterialColor* color, bool isUseLightColor)
{
    u32 constantColor;
    sCommandPointer = nw::gfx::copyCommands6(sCommandPointer, &fragmentShader->mCombinerBufferCommands[0]);
    al::getLiveActorKit();
    for (s32 i = 0; (u32)i < 6; i++) {
        nw::gfx::ResTextureCombiner* combiner = &fragmentShader->mTextureCombiners[i];
        if (!isUseLightColor || (u8)combiner->mConstantType != 5) {
            switch ((u8)combiner->mConstantType) {
            case 1:
                constantColor = color->mPackedConstants[1];
                break;
            case 2:
                constantColor = color->mPackedConstants[2];
                break;
            case 3:
                constantColor = color->mPackedConstants[3];
                break;
            case 4:
                constantColor = color->mPackedConstants[4];
                break;
            case 5:
                constantColor = color->mPackedConstants[5];
                break;
            case 6:
                constantColor = color->mPackedEmission;
                break;
            case 7:
                constantColor = color->mPackedAmbient;
                break;
            case 8:
                constantColor = color->mPackedDiffuse;
                break;
            case 9:
                constantColor = color->mPackedSpecular0;
                break;
            case 10:
                constantColor = color->mPackedSpecular1;
                break;
            case 0: default:
                constantColor = color->mPackedConstants[0];
                break;
            }
            combiner->mConstantColor = constantColor;
            sCommandPointer = nw::gfx::copyCommands6(sCommandPointer, &combiner->mCommands[0]);
        }
    }
}
