#pragma once

#include "Library/Nn/Light.hpp"
#include "Library/Nn/VertexAttribute.hpp"
#include "Types.hpp"

namespace nngx { class AttributeBinding; }
namespace nngx { class Program; }
namespace nngx { class Shader; }
namespace nngx { class ShaderBinary; }
namespace nngx { class Uniform; }

// A shader program with the values of its uniforms, including the reserved ones that set up the fragment pipeline (lights, material, fog, gas, shadows, texture combiners).
// 0xe9c bytes, as far as is known
class nngx::Program
{
public:
    nngx::Program* mNext; // 0
    s32 mId; // 4
    s32 mFragmentShader; // 8
    nngx::Shader* mVertexShader; // C
    nngx::Shader* mGeometryShader; // 10
    bool mIsAttachmentChanged; // 14
    bool mIsDeleteRequested; // 15
    bool mIsLinked; // 16
    bool mIsShaderChanged; // 17
    nngx::AttributeBinding* mAttributeBindings; // 18
    nngx::Uniform* mUniforms; // 1C
    s32 mUniformNum; // 20
    s32 mFirstGeometryUniform; // 24
    s32 mFirstReservedUniform; // 28
    f32* mVertexUniformValues; // 2C
    s32 mVertexUniformRegisters[96]; // 30
    s32 mVertexUniformRegisterNum; // 1B0
    s32 mVertexUniformDirtyBits[3]; // 1B4
    f32* mGeometryUniformValues; // 1C0
    s32 mGeometryUniformRegisters[96]; // 1C4
    s32 mGeometryUniformRegisterNum; // 344
    s32 mGeometryUniformDirtyBits[3]; // 348
    nngx::VertexAttribute mVertexAttributes[12]; // 354
    nngx::ShaderBinary* mShaderBinary; // 3E4
    s32 mVertexEntry; // 3E8
    s32 mGeometryEntry; // 3EC
    s32 mOutputAttributeClock; // 3F0
    bool mHasGeometryShader; // 3F4
    u8 unk3F5[0x1];
    u8 mRegisterMasks[189]; // 3F6
    u8 unk4B3[0x1];
    s32 mRegisterValues[189]; // 4B4
    s32 mRegisterDirtyFlags[6]; // 7A8
    u8 unk7C0[0x1ac];
    bool mIsReflectionLutDisabled; // 96C
    bool mIsPrimaryShadowed; // 96D
    bool mIsSecondaryShadowed; // 96E
    bool mIsAlphaShadowed; // 96F
    bool mIsBumpRenormalized; // 970
    u8 unk971[0x3];
    s32 mLightingSamplers[6]; // 974
    s32 mLightEnvConfig; // 98C
    f32 mSceneAmbient[4]; // 990
    nngx::Light mLights[8]; // 9A0
    f32 mMaterialAmbient[4]; // D20
    f32 mMaterialDiffuse[4]; // D30
    f32 mMaterialSpecular0[4]; // D40
    f32 mMaterialSpecular1[4]; // D50
    f32 mMaterialEmission[4]; // D60
    s32 mProcTexSamplers[7]; // D70
    s32 mProcTexSamplerType; // D8C
    f32 mProceduralTextureBias; // D90
    f32 mProceduralTextureNoiseU[3]; // D94
    f32 mProceduralTextureNoiseV[3]; // DA0
    s32 mTextureSamplerTypes[3]; // DAC
    s32 mFragmentOperationMode; // DB8
    f32 mShadowPenumbraBias; // DBC
    f32 mShadowPenumbraScale; // DC0
    f32 mShadowZBias; // DC4
    f32 mShadowZScale; // DC8
    f32 mWScale; // DCC
    f32 mClippingPlane[4]; // DD0
    f32 mAlphaRef; // DE0
    s32 mFogLut; // DE4
    f32 mFogColor[3]; // DE8
    bool mIsGasAutoAcc; // DF4
    u8 unkDF5[0x3];
    s32 mGasSamplers[3]; // DF8
    f32 mGasLightXY[3]; // E04
    f32 mGasLightZ[4]; // E10
    f32 mGasDeltaZ; // E20
    f32 mGasAccumulationMax; // E24
    f32 mGasAttenuation; // E28
    f32 mTexEnvConstColors[24]; // E2C
    f32 mTexEnvBufferColor[4]; // E8C
};
