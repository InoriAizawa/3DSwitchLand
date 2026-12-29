#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/ShadowTexture.hpp"
#include "Library/Nw/TextureMatrixMode.hpp"
#include "Types.hpp"

struct S_002F40A4_;
namespace nw { namespace gfx { class ResFragmentShader; } }
namespace nw { namespace gfx { class ResMaterialColor; } }
namespace nw { namespace gfx { class ResMaterialData; } }
namespace nw { namespace gfx { class ResShaderProgram; } }
namespace nw { namespace gfx { class ShaderContext; } }
namespace sead { class Matrix44f; }

// 0xdc bytes, as far as is known
struct S_002F40A4_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x10];
    s32 unk28; // 28
    u8 unk2C[0x1c];
    s32 unk48; // 48
    u8 unk4C[0x88];
    s32 unkD4; // D4
    s32 unkD8; // D8
};

// 0x88 bytes, as far as is known
class nw::gfx::ResShaderProgram
{
public:
    s32 unk0; // 0
    u8 unk4[0x8];
    s32 mVertexExeIndex; // C
    s32 mGeometryExeIndex; // 10
    s32 mSymbolNum; // 14
    s32 mSymbolsOffset; // 18
    u8 unk1C[0x60];
    void* mCommandCache; // 7C
    s32 mCommandCacheSize; // 80
    s32 mOwnerShaderOffset; // 84
};

// The colors of a material, as numbers and packed for the GPU.
// 0xdc bytes, as far as is known
class nw::gfx::ResMaterialColor
{
public:
    sead::Color4f mEmission; // 0
    sead::Color4f mAmbient; // 10
    sead::Color4f mDiffuse; // 20
    sead::Color4f mSpecular0; // 30
    sead::Color4f mSpecular1; // 40
    sead::Color4f mConstants[6]; // 50
    u32 mPackedEmission; // B0
    u32 mPackedAmbient; // B4
    u32 mPackedDiffuse; // B8
    u32 mPackedSpecular0; // BC
    u32 mPackedSpecular1; // C0
    u32 mPackedConstants[6]; // C4
};

// A material as it lies in a graphics file, and the copies of it that a model's own materials have.
// 0x2d8 bytes, as far as is known
class nw::gfx::ResMaterialData
{
public:
    s32 mTypeInfo; // 0
    u8 unk4[0x8];
    s32 mNameOffset; // C
    u8 unk10[0x8];
    u32 mFlags; // 18
    s32 mTextureCoordinateConfig; // 1C
    u8 unk20[0x4];
    nw::gfx::ResMaterialColor mColor; // 24
    u8 unk100[0x68];
    s32 mTextureCoordinatorNum; // 168
    nw::gfx::ResTextureCoordinator mTextureCoordinators[3]; // 16C
    s32 mTextureMapperOffsets[3]; // 274
    s32 mProceduralTextureMapperOffset; // 280
    s32 mShaderOffset; // 284
    s32 mFragmentShaderOffset; // 288
    s32 mShaderProgramIndex; // 28C
    s32 mShaderParameterNum; // 290
    s32 mShaderParametersOffset; // 294
    s32 mLightSetIndex; // 298
    s32 mFogIndex; // 29C
    u8 unk2A0[0x8];
    u32 mTextureCoordinatorsHash; // 2A8
    u32 mTextureSamplersHash; // 2AC
    u32 mTextureMappersHash; // 2B0
    u32 mMaterialColorHash; // 2B4
    u32 mRasterizationHash; // 2B8
    u8 unk2BC[0x4];
    u32 mFragmentLightingTableHash; // 2C0
    u32 mFragmentLightingTableParametersHash; // 2C4
    u8 unk2C8[0x8];
    u32 mFragmentOperationHash; // 2D0
    u8 unk2D4[0x4];
};

namespace nw { namespace gfx { void calcTextureMatrix(sead::Matrix44f* out, TextureMatrixMode mode, f32 scaleS, f32 scaleT, f32 rotate, f32 translateS, f32 translateT); } } // 002F3824
namespace nw { namespace gfx { void sendMaterialShaderParameters(nw::gfx::ShaderContext* shaderContext, nw::gfx::ResShaderProgram* shaderProgram, nw::gfx::ResMaterialData* material); } } // 002F3ABC
namespace nw { namespace gfx { void sendTextureCombiners(nw::gfx::ResFragmentShader* fragmentShader, nw::gfx::ResMaterialColor* color, bool isUseLightColor); } } // 002F40A4
