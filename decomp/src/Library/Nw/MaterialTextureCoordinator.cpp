#include "Library/Nw/MaterialTextureCoordinator.hpp"

#include "Enemy/GessoUpdateVelocity.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Fog/ViewUpdater.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/PlayerSoundBank.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Nw/ShaderReference.hpp"
#include "Library/Nw/ShadowTexture.hpp"
#include "Library/Nw/TextureMatrixMode.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Types.hpp"

extern nn::Handle cCurrentProcess_003A20FC;
extern u32 sTextureCoordinateConfigs[6];

// The textures' matrices and mapping, as uniforms of the vertex shader.
void nw::gfx::sendTextureCoordinators(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::ResMaterialData* material)
{
    s32 textureMatrix[13];
    f32 projectionOffsets[4];
    sead::Matrix44f calculatedMatrix;
    f32 sourceCoordinates[4];
    s32 coordinateConfigs[6];
    s32 projectionMatrix[14];
    u32* nextCommand;
    f32 m;
    u32 sTextureCoordinateConfigs2 = sTextureCoordinateConfigs[0];
    u32 sTextureCoordinateConfigs3 = sTextureCoordinateConfigs[2];
    u32 sTextureCoordinateConfigs4 = sTextureCoordinateConfigs[3];
    u32 sTextureCoordinateConfigs5 = sTextureCoordinateConfigs[4];
    u32 sTextureCoordinateConfigs6 = sTextureCoordinateConfigs[5];
    coordinateConfigs[1] = sTextureCoordinateConfigs[1];
    coordinateConfigs[5] = sTextureCoordinateConfigs6;
    coordinateConfigs[0] = sTextureCoordinateConfigs2;
    coordinateConfigs[2] = sTextureCoordinateConfigs3;
    coordinateConfigs[3] = sTextureCoordinateConfigs4;
    coordinateConfigs[4] = sTextureCoordinateConfigs5;
    u32* sCommandPointer2 = sCommandPointer;
    s32 configCommand = coordinateConfigs[(u8)material->mTextureCoordinateConfig] | 0x1000;
    sCommandPointer2[1] = 0xA0080;
    *sCommandPointer2 = configCommand;
    sCommandPointer = &sCommandPointer2[2];
    sourceCoordinates[0] = 0.0f;
    sourceCoordinates[1] = 0.0f;
    sourceCoordinates[2] = 0.0f;
    s32 textureCoordinatorNum = material->mTextureCoordinatorNum;
    s32 boolConstants = shaderContext->mVertexBoolConstants & ~0x600;
    shaderContext->mVertexBoolConstants = boolConstants;
    s32 boolConstants2 = (textureCoordinatorNum > 1 ? boolConstants | 0x2000 : boolConstants & ~0x2000) & ~0x800;
    shaderContext->mVertexBoolConstants = boolConstants2;
    shaderContext->mVertexBoolConstants = textureCoordinatorNum > 2 ? boolConstants2 | 0x4000 : boolConstants2 & ~0x4000;
    s32 index = 0;
    field<s32>(projectionMatrix, 0x34) = 0;
    if (textureCoordinatorNum > 0) {
        do {
            nw::gfx::ResTextureCoordinator* coordinator = &material->mTextureCoordinators[index];
            if (coordinator->mIsEnabled) {
                if (!coordinator->mIsMatrixDirty) {
                    m = coordinator->mMatrix.m[0][1];
                    f32 m2 = coordinator->mMatrix.m[0][2];
                    f32 m3 = coordinator->mMatrix.m[0][3];
                    f32 m4 = coordinator->mMatrix.m[1][0];
                    f32 m5 = coordinator->mMatrix.m[1][1];
                    f32 m6 = coordinator->mMatrix.m[1][2];
                    f32 m7 = coordinator->mMatrix.m[1][3];
                    field<f32>(textureMatrix, 0x0) = coordinator->mMatrix.m[0][0];
                    field<f32>(textureMatrix, 0x4) = m;
                    field<f32>(textureMatrix, 0x8) = m2;
                    field<f32>(textureMatrix, 0xC) = m3;
                    field<f32>(textureMatrix, 0x10) = m4;
                    field<f32>(textureMatrix, 0x14) = m5;
                    field<f32>(textureMatrix, 0x18) = m6;
                    field<f32>(textureMatrix, 0x1C) = m7;
                    copy<4>((void*)((s32)textureMatrix + 32), (void*)coordinator->mMatrix.m[2]);
                } else {
                    nw::gfx::calcTextureMatrix(&calculatedMatrix, (TextureMatrixMode)(u8)coordinator->mMatrixMode, coordinator->mScaleS, coordinator->mScaleT, coordinator->mRotate, coordinator->mTranslateS, coordinator->mTranslateT);
                    copy<4>(textureMatrix, &calculatedMatrix);
                    copy<4>((void*)((s32)textureMatrix + 16), &calculatedMatrix.m[4]);
                    copy<4>((void*)((s32)textureMatrix + 32), &calculatedMatrix.m[8]);
                    copy<4>(&coordinator->mMatrix, textureMatrix);
                    copy<4>((void*)coordinator->mMatrix.m[1], (void*)((s32)textureMatrix + 16));
                    copy<4>((void*)coordinator->mMatrix.m[2], (void*)((s32)textureMatrix + 32));
                    coordinator->mIsMatrixDirty = false;
                }
                s32 mappingMethod = (u8)coordinator->mMappingMethod;
                switch (mappingMethod) {
                case 0:
                    sourceCoordinates[index] = (f32)coordinator->mSourceCoordinate;
                    shaderContext->mVertexBoolConstants = shaderContext->mVertexBoolConstants | lsl(1, index + 9);
                    break;
                case 1:
                    if (camera) {
                        sourceCoordinates[index] = (f32)(u32)mappingMethod + 2.0f;
                        f32 m8 = camera->mInverseViewMatrix.m[0][1];
                        f32 m9 = camera->mInverseViewMatrix.m[0][2];
                        f32 m10 = camera->mInverseViewMatrix.m[0][3];
                        f32 m11 = camera->mInverseViewMatrix.m[1][0];
                        f32 m12 = camera->mInverseViewMatrix.m[1][1];
                        f32 m13 = camera->mInverseViewMatrix.m[1][2];
                        f32 m14 = camera->mInverseViewMatrix.m[1][3];
                        field<f32>(textureMatrix, 0x0) = camera->mInverseViewMatrix.m[0][0];
                        field<f32>(textureMatrix, 0x4) = m8;
                        field<f32>(textureMatrix, 0x8) = m9;
                        field<f32>(textureMatrix, 0xC) = m10;
                        field<f32>(textureMatrix, 0x10) = m11;
                        field<f32>(textureMatrix, 0x14) = m12;
                        field<f32>(textureMatrix, 0x18) = m13;
                        field<f32>(textureMatrix, 0x1C) = m14;
                        s32 m15 = bits(camera->mInverseViewMatrix.m[2][0]);
                        s32 m16 = bits(camera->mInverseViewMatrix.m[2][1]);
                        s32 m17 = bits(camera->mInverseViewMatrix.m[2][2]);
                        field<s32>(textureMatrix, 0x2C) = bits(camera->mInverseViewMatrix.m[2][3]);
                        field<s32>(textureMatrix, 0x20) = m15;
                        field<s32>(textureMatrix, 0x24) = m16;
                        field<s32>(textureMatrix, 0x28) = m17;
                    }
                    break;
                case 2:
                    sourceCoordinates[index] = (f32)(u32)mappingMethod + 2.0f;
                    break;
                case 3:
                    if (camera) {
                        s32 v8 = field<s32>(textureMatrix, 0xC);
                        s32 offsetIndex = index;
                        if (offsetIndex == 0) {
                            projectionOffsets[0] = flt(v8);
                        } else {
                            projectionOffsets[2] = flt(v8);
                        }
                        s32 v10 = field<s32>(textureMatrix, 0x1C);
                        if (offsetIndex == 0) {
                            projectionOffsets[1] = flt(v10);
                        } else {
                            projectionOffsets[3] = flt(v10);
                        }
                        field<f32>(textureMatrix, 0xC) = 0.0f;
                        field<f32>(textureMatrix, 0x1C) = 0.0f;
                        nn::math::MTX34Mult((sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)textureMatrix, &camera->mTextureProjectionMatrix);
                        nn::math::MTX34Mult((sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)textureMatrix, &camera->mViewMatrix);
                        field<s32>(projectionMatrix, 0x34) = 1;
                    }
                    break;
                case 4:
                    if (camera) {
                        projectionOffsets[0] = field<f32>(textureMatrix, 0xC);
                        projectionOffsets[1] = field<f32>(textureMatrix, 0x1C);
                        field<f32>(textureMatrix, 0xC) = 0.0f;
                        field<f32>(textureMatrix, 0x1C) = 0.0f;
                        f32 x13 = camera->getNear();
                        f32 far3 = camera->getFar();
                        nw::gfx::ProjectionUpdater* projectionUpdater = camera->mProjectionUpdater;
                        f32 farDistance2 = far3;
                        calculatedMatrix.m[2] = flt(vcall<s32>(projectionUpdater, 0x14));
                        nn::math::MTX34Copy((sead::Matrix34f*)projectionMatrix, &camera->mTextureProjectionMatrix);
                        s32 projectionType = field<s32>(bits(calculatedMatrix.m[2]), 0x0);
                        if (projectionType == (s32)(s32)0x80000000 || projectionType == 0x20000000) {
                            field<s32>(textureMatrix, 0x30) = (s32)&calculatedMatrix;
                            f32 scale = 1.0f / (farDistance2 - x13);
                            sead::Matrix34f* matrix34f = nn::math::MTX34Identity();
                            nn::math::MTX34Copy((sead::Matrix34f*)field<s32>(textureMatrix, 0x30), matrix34f);
                            calculatedMatrix.m[0] = scale;
                            calculatedMatrix.m[1] = 0.0f;
                            calculatedMatrix.m[2] = 0.0f;
                            calculatedMatrix.m[3] = 0.0f;
                            calculatedMatrix.m[4] = 0.0f;
                            calculatedMatrix.m[5] = scale;
                            calculatedMatrix.m[6] = 0.0f;
                            calculatedMatrix.m[7] = 0.0f;
                            calculatedMatrix.m[8] = 0.0f;
                            calculatedMatrix.m[9] = 0.0f;
                            calculatedMatrix.m[10] = scale;
                            calculatedMatrix.m[11] = 0.0f;
                            nn::math::MTX34Mult((sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)&calculatedMatrix);
                        } else if (projectionType == 0x40000000) {
                            f32 depthScale = -1.0f / (farDistance2 - x13);
                            field<f32>(projectionMatrix, 0x28) = depthScale;
                            field<f32>(projectionMatrix, 0x2C) = x13 * depthScale;
                        }
                        nn::math::MTX34Mult((sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)projectionMatrix);
                        nn::math::MTX34Mult((sead::Matrix34f*)textureMatrix, (sead::Matrix34f*)textureMatrix, &camera->mViewMatrix);
                        field<s32>(projectionMatrix, 0x34) = 1;
                    }
                    break;
                default:
                    break;
                }
                s32 registerCommand = index * 3 + (s32)(s32)0x8000000B;
                u32* sCommandPointer3 = sCommandPointer;
                s32 rowNum = index == 2 ? 2 : 3;
                if (rowNum == 1) {
                    *sCommandPointer3 = registerCommand;
                    sCommandPointer3[1] = (s32)(s32)0x804F02C0;
                    nw::gfx::writeUniform1x4((f32*)&sCommandPointer3[2], (f32*)textureMatrix);
                    nextCommand = &sCommandPointer[6];
                } else if (rowNum == 2) {
                    *sCommandPointer3 = registerCommand;
                    sCommandPointer3[1] = (s32)(s32)0x808F02C0;
                    nw::gfx::writeUniform2x4((f32*)&sCommandPointer3[2], (f32*)textureMatrix);
                    nextCommand = &sCommandPointer[10];
                } else if (rowNum == 3) {
                    *sCommandPointer3 = registerCommand;
                    sCommandPointer3[1] = 0xF02C0;
                    nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer3[2], (f32*)textureMatrix, 0xBF02C1);
                    nextCommand = &sCommandPointer[16];
                } else {
                    if (rowNum != 4) goto L132;
                    *sCommandPointer3 = registerCommand;
                    sCommandPointer3[1] = 0xF02C0;
                    nw::gfx::writeUniform4x4WithHeader((f32*)&sCommandPointer3[2], (f32*)textureMatrix, 0xFF02C1);
                    nextCommand = &sCommandPointer[20];
                }
                sCommandPointer = nextCommand;
            }
        L132:;
            index++;
        } while (textureCoordinatorNum > index);
        if (field<s32>(projectionMatrix, 0x34) != 0) {
            u32* sCommandPointer4 = sCommandPointer;
            *sCommandPointer4 = (s32)(s32)0x80000013;
            sCommandPointer4[1] = (s32)(s32)0x804F02C0;
            nw::gfx::writeUniform1x4((f32*)&sCommandPointer4[2], (f32*)projectionOffsets);
            sCommandPointer = &sCommandPointer[6];
        }
    }
    u32* sCommandPointer5 = sCommandPointer;
    *sCommandPointer5 = (s32)(s32)0x8000000A;
    sCommandPointer5[1] = (s32)(s32)0x804F02C0;
    nw::gfx::writeUniform1x3((f32*)&sCommandPointer5[2], (f32*)sourceCoordinates);
    sCommandPointer = &sCommandPointer[6];
}

// The tables of the lighting's parts that are on: reflectance, distribution and fresnel.
void nw::gfx::sendLightingLookupTables(nw::gfx::ResFragmentLighting* lighting, nw::gfx::ResFragmentLightingTable* tables)
{
    s32 v = 0;
    u32 flags = lighting->mFlags;
    s32 noDistribution0 = 2 & ~flags;
    s32 noDistribution1 = 4 & ~flags;
    s32 v4 = ((0 != 0) != 0);
    s32 noReflectance = 32 & ~flags;
    s32 isReflectance = noReflectance == 0 ? 1 : 0;
    s32 fresnelConfig = (u8)lighting->mFresnelConfig;
    if (fresnelConfig != 0) fresnelConfig = 1;
    s32 isFresnel = fresnelConfig;
    s32 reflectanceROffset = tables->mReflectanceROffset;
    s32 reflectanceR = (s32)(reflectanceROffset != 0 ? (u8*)tables + reflectanceROffset : (u8*)(void*)v);
    if (reflectanceR != 0 && isReflectance != 0) {
        s32 v10 = field<s32>(reflectanceR, 0x8);
        nw::gfx::ResImageLookupTable* reflectanceRTable = v10 != 0 ? (nw::gfx::ResImageLookupTable*)(reflectanceR + v10 + 8) : (nw::gfx::ResImageLookupTable*)v;
        s32 reflectanceRType = reflectanceRTable->unk0;
        if (reflectanceRType != (s32)(s32)0x80000000) {
            if (reflectanceRType != 0x40000000) {
                reflectanceRTable = NULL;
            } else {
                s32 commandsSize = reflectanceRTable->mCommandsSize;
                reflectanceRTable = commandsSize != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)reflectanceRTable + commandsSize + 0xC) : (nw::gfx::ResImageLookupTable*)v;
            }
        }
        u32 sLookupTableAbsRegister2 = sLookupTableAbsRegister;
        sLookupTableAbsRegister = reflectanceRTable->mIsAbs ? (s32)(sLookupTableAbsRegister2 & ~0x2000000) : (s32)(sLookupTableAbsRegister2 | 0x2000000);
        sLookupTableInputRegister = sLookupTableInputRegister & ~0x7000000 | field<s32>(reflectanceR, 0x0) << 0x18;
        sLookupTableScaleRegister = sLookupTableScaleRegister & ~0x7000000 | field<s32>(reflectanceR, 0x4) << 0x18;
        nw::gfx::writeLookupTable(reflectanceRTable, 6);
    }
    s32 reflectanceGOffset = tables->mReflectanceGOffset;
    s32 reflectanceG = (s32)(reflectanceGOffset != 0 ? (u8*)tables + reflectanceGOffset + 0x4 : (u8*)(void*)v);
    if (reflectanceG != 0 && isReflectance != 0) {
        s32 v15 = field<s32>(reflectanceG, 0x8);
        nw::gfx::ResImageLookupTable* reflectanceGTable = v15 != 0 ? (nw::gfx::ResImageLookupTable*)(reflectanceG + v15 + 8) : (nw::gfx::ResImageLookupTable*)v;
        s32 reflectanceGType = reflectanceGTable->unk0;
        if (reflectanceGType != (s32)(s32)0x80000000) {
            if (reflectanceGType != 0x40000000) {
                reflectanceGTable = NULL;
            } else {
                s32 commandsSize2 = reflectanceGTable->mCommandsSize;
                reflectanceGTable = commandsSize2 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)reflectanceGTable + commandsSize2 + 0xC) : (nw::gfx::ResImageLookupTable*)v;
            }
        }
        u32 sLookupTableAbsRegister3 = sLookupTableAbsRegister;
        sLookupTableAbsRegister = reflectanceGTable->mIsAbs ? (s32)(sLookupTableAbsRegister3 & ~0x200000) : (s32)(sLookupTableAbsRegister3 | 0x200000);
        sLookupTableInputRegister = sLookupTableInputRegister & ~0x700000 | (u32)(field<s32>(reflectanceG, 0x0) << 0x18) >> 4;
        sLookupTableScaleRegister = sLookupTableScaleRegister & ~0x700000 | (u32)(field<s32>(reflectanceG, 0x4) << 0x18) >> 4;
        nw::gfx::writeLookupTable(reflectanceGTable, 5);
    }
    s32 reflectanceBOffset = tables->mReflectanceBOffset;
    s32 reflectanceB = (s32)(reflectanceBOffset != 0 ? (u8*)tables + reflectanceBOffset + 0x8 : (u8*)(void*)v);
    if (reflectanceB != 0 && isReflectance != 0) {
        s32 v20 = field<s32>(reflectanceB, 0x8);
        nw::gfx::ResImageLookupTable* reflectanceBTable = v20 != 0 ? (nw::gfx::ResImageLookupTable*)(reflectanceB + v20 + 8) : (nw::gfx::ResImageLookupTable*)v;
        s32 reflectanceBType = reflectanceBTable->unk0;
        if (reflectanceBType != (s32)(s32)0x80000000) {
            if (reflectanceBType != 0x40000000) {
                reflectanceBTable = NULL;
            } else {
                s32 commandsSize3 = reflectanceBTable->mCommandsSize;
                reflectanceBTable = commandsSize3 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)reflectanceBTable + commandsSize3 + 0xC) : (nw::gfx::ResImageLookupTable*)v;
            }
        }
        u32 sLookupTableAbsRegister4 = sLookupTableAbsRegister;
        sLookupTableAbsRegister = reflectanceBTable->mIsAbs ? (s32)(sLookupTableAbsRegister4 & ~0x20000) : (s32)(sLookupTableAbsRegister4 | 0x20000);
        sLookupTableInputRegister = sLookupTableInputRegister & ~0x70000 | (u32)(field<s32>(reflectanceB, 0x0) << 0x18) >> 8;
        sLookupTableScaleRegister = sLookupTableScaleRegister & ~0x70000 | (u32)(field<s32>(reflectanceB, 0x4) << 0x18) >> 8;
        nw::gfx::writeLookupTable(reflectanceBTable, 4);
    }
    s32 distribution0Offset = tables->mDistribution0Offset;
    s32 distribution0 = (s32)(distribution0Offset != 0 ? (u8*)tables + distribution0Offset + 0xC : (u8*)(void*)v);
    if (distribution0 != 0 && (noDistribution0 == 0 ? 1 : 0) != 0) {
        s32 v25 = field<s32>(distribution0, 0x8);
        nw::gfx::ResImageLookupTable* distribution0Table = v25 != 0 ? (nw::gfx::ResImageLookupTable*)(distribution0 + v25 + 8) : (nw::gfx::ResImageLookupTable*)v;
        s32 distribution0Type = distribution0Table->unk0;
        if (distribution0Type != (s32)(s32)0x80000000) {
            if (distribution0Type != 0x40000000) {
                distribution0Table = NULL;
            } else {
                s32 commandsSize4 = distribution0Table->mCommandsSize;
                distribution0Table = commandsSize4 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)distribution0Table + commandsSize4 + 0xC) : (nw::gfx::ResImageLookupTable*)v;
            }
        }
        u32 sLookupTableAbsRegister5 = sLookupTableAbsRegister;
        sLookupTableAbsRegister = distribution0Table->mIsAbs ? (s32)(sLookupTableAbsRegister5 & ~2) : (s32)(sLookupTableAbsRegister5 | 2);
        sLookupTableInputRegister = (u8)field<s32>(distribution0, 0x0) | sLookupTableInputRegister & ~7;
        sLookupTableScaleRegister = (u8)field<s32>(distribution0, 0x4) | sLookupTableScaleRegister & ~7;
        nw::gfx::writeLookupTable(distribution0Table, 0);
    }
    s32 distribution1Offset = tables->mDistribution1Offset;
    s32 distribution1 = (s32)(distribution1Offset != 0 ? (u8*)tables + distribution1Offset + 0x10 : (u8*)(void*)v);
    if (distribution1 != 0 && (noDistribution1 == 0 ? 1 : 0) != 0) {
        s32 v30 = field<s32>(distribution1, 0x8);
        nw::gfx::ResImageLookupTable* distribution1Table = v30 != 0 ? (nw::gfx::ResImageLookupTable*)(distribution1 + v30 + 8) : (nw::gfx::ResImageLookupTable*)v;
        s32 distribution1Type = distribution1Table->unk0;
        if (distribution1Type != (s32)(s32)0x80000000) {
            if (distribution1Type != 0x40000000) {
                distribution1Table = NULL;
            } else {
                s32 commandsSize5 = distribution1Table->mCommandsSize;
                distribution1Table = commandsSize5 != 0 ? (nw::gfx::ResImageLookupTable*)((u8*)distribution1Table + commandsSize5 + 0xC) : (nw::gfx::ResImageLookupTable*)v;
            }
        }
        u32 sLookupTableAbsRegister6 = sLookupTableAbsRegister;
        sLookupTableAbsRegister = distribution1Table->mIsAbs ? (s32)(sLookupTableAbsRegister6 & ~32) : (s32)(sLookupTableAbsRegister6 | 32);
        sLookupTableInputRegister = sLookupTableInputRegister & ~0x70 | (u32)(field<s32>(distribution1, 0x0) << 0x18) >> 0x14;
        sLookupTableScaleRegister = sLookupTableScaleRegister & ~0x70 | (u32)(field<s32>(distribution1, 0x4) << 0x18) >> 0x14;
        nw::gfx::writeLookupTable(distribution1Table, 1);
    }
    s32 fresnelOffset = tables->mFresnelOffset;
    s32 fresnel = (s32)(fresnelOffset != 0 ? (u8*)tables + fresnelOffset + 0x14 : (u8*)(void*)v);
    if (fresnel != 0 && isFresnel != 0) {
        s32 v35 = field<s32>(fresnel, 0x8);
        nw::gfx::ResImageLookupTable* fresnelTable = v35 != 0 ? (nw::gfx::ResImageLookupTable*)(fresnel + v35 + 8) : (nw::gfx::ResImageLookupTable*)v;
        s32 fresnelType = fresnelTable->unk0;
        if (fresnelType != (s32)(s32)0x80000000) {
            if (fresnelType != 0x40000000) {
                fresnelTable = NULL;
            } else {
                s32 commandsSize6 = fresnelTable->mCommandsSize;
                s32* p = &fresnelTable->mCommandsSize;
                if (commandsSize6 != 0) v = (s32)((u8*)p + commandsSize6);
                fresnelTable = (nw::gfx::ResImageLookupTable*)v;
            }
        }
        u32 sLookupTableAbsRegister7 = sLookupTableAbsRegister;
        sLookupTableAbsRegister = fresnelTable->mIsAbs ? (s32)(sLookupTableAbsRegister7 & ~0x2000) : (s32)(sLookupTableAbsRegister7 | 0x2000);
        sLookupTableInputRegister = sLookupTableInputRegister & ~0x7000 | (u32)(field<s32>(fresnel, 0x0) << 0x18) >> 0xC;
        sLookupTableScaleRegister = sLookupTableScaleRegister & ~0x7000 | (u32)(field<s32>(fresnel, 0x4) << 0x18) >> 0xC;
        nw::gfx::writeLookupTable(fresnelTable, 3);
    }
    u32 sLookupTableInputRegister2 = sLookupTableInputRegister;
    u32* sCommandPointer2 = sCommandPointer;
    u32 sLookupTableScaleRegister2 = sLookupTableScaleRegister;
    *sCommandPointer2 = sLookupTableAbsRegister;
    sCommandPointer2[1] = (s32)(s32)0x802F01D0;
    sCommandPointer2[2] = sLookupTableInputRegister2;
    sCommandPointer2[3] = sLookupTableScaleRegister2;
    sCommandPointer = &sCommandPointer2[4];
}

// The third of the handlers after nn::dbg's panic handler; it asks for the process and forgets the answer.
s32 func_002F5410(s32 a0, s32 a1, s32 a2, s32 a3)
{
    u32 b10;
    b10 = a3;
    nn::svc::GetProcessId(&b10, cCurrentProcess_003A20FC);
    return a0;
}

s32 func_002F5438(s32 a0, s32 a1, s32 a2, s32 a3)
{
    u32 b10;
    b10 = a3;
    nn::svc::GetProcessId(&b10, cCurrentProcess_003A20FC);
    return a0;
}

void func_002F5460()
{
    nn::dbg::Break(1);
}

void nn::dbg::defaultResultPanicHandler()
{
    nn::dbg::Break(1);
}

bool rp::loadSoundLuigi(al::SeadAudioPlayer* player, s32 soundId, s32 param)
{
    return rp::loadSoundPlayerVoice(player, soundId, param, true);
}

bool rp::loadSoundPlayerVoice(al::SeadAudioPlayer* player, s32 soundId, s32 param, bool isLuigi)
{
    s32 soundInfo[7];
    PlayerSoundBank* playerSoundBank;
    s32 isLoaded;
    if (!rp::isPlayerVoiceId(al::getSoundPlayerId(soundId))) return player->loadSound(soundId, param);
    field<s32>(soundInfo, 0x0) = 0;
    field<u8>(soundInfo, 0x18) = 0;
    field<s32>(soundInfo, 0x14) = 0;
    field<u8>(soundInfo, 0x19) = 0;
    field<s32>(soundInfo, 0x4) = -1;
    field<s32>(soundInfo, 0x8) = -1;
    field<s32>(soundInfo, 0xC) = -1;
    field<s32>(soundInfo, 0x10) = -1;
    sead::AudioPlayer* audioPlayer = player->mAudioPlayer;
    vcall<void>(audioPlayer, 0x40, (s32)soundInfo, soundId);
    s32 luigiBankId = field<s32>(soundInfo, 0x4);
    s32 i = 0;
    for (;;) {
        playerSoundBank = &sPlayerSoundBanks[i];
        if (playerSoundBank->mMarioBankId == luigiBankId) break;
        i++;
        if (i < 4) continue;
        isLoaded = 0;
        return isLoaded;
    }
    isLoaded = 0;
    if (!playerSoundBank) return isLoaded;
    isLoaded = player->loadSound(soundId, 1);
    if (!playerSoundBank->mIsLoadBank) return isLoaded;
    if (isLuigi) luigiBankId = playerSoundBank->mLuigiBankId;
    isLoaded = isLoaded & player->loadSound(luigiBankId, -1);
    return isLoaded;
}
