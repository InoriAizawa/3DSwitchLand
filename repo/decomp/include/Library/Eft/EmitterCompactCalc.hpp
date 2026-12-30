#pragma once

#include "Library/Eft/EmitterSetBackup.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002EE870;
struct S_002EEB68;
struct S_002EF5C0_28C;
struct S_002EF63C_28C;
struct S_002EF63C_2A8;
struct S_002EF63C_2A8_4;
struct S_002EFC3C;
struct S_002EFC3C_;
struct S_002EFC3C__;
struct S_002EFC3C___;
struct S_002EFC3C____;
struct S_002EFC3C_____;
struct S_002EFC3C______;
struct S_002EFC3C________;
struct S_002EFC3C_________;
struct S_002EFC3C__________;
struct S_002EFC3C___________;
namespace nw { namespace eft { class CompactRenderer; } }
namespace nw { namespace eft { class EditorEmitterSet; } }
namespace nw { namespace eft { class EmitterCompactCalc; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class Renderer; } }
namespace nw { namespace eft { class ResEmitter; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace eft { class System; } }
namespace sead { class Vector4f; }

// 0x8 bytes, as far as is known
class nw::eft::ResEmitter
{
public:
    s32 mDataOffset; // 0
    nw::eft::EmitterData* mData; // 4
};

// An emitter set sent by the effect editor on the PC, which takes the place of the loaded one with the same name.
// 0x3c8 bytes, as far as is known
class nw::eft::EditorEmitterSet
{
public:
    void bind(s32 backupIndex, nw::eft::Resource* resource, s32 emitterSetId); // 002EF5C0
    void unbind(nw::eft::Resource* resource); // 002EF63C
    void setOrder(s32 order); // 002EF704

    u8 unk0[0x114];
    sead::FixedSafeString<64> mName; // 114
    sead::FixedSafeString<128> mEditorText; // 160
    s32 mOrder; // 1EC
    void* mEmitters[32]; // 1F0
    nw::eft::EmitterSetBackup mBackups[2]; // 270
    nw::eft::System* mSystem; // 2A8
    nw::eft::ResEmitter mResEmitters[32]; // 2AC
    u8 unk3AC[0x14];
    s32 mUserData; // 3C0
    s32 unk3C4; // 3C4
};

// 0x18 bytes, as far as is known
struct S_002EFC3C________
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_002EFC3C_____
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C____
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C___
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C_________
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C______
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002EEB68
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002EF63C_2A8_4
{
    nw::eft::Resource* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002EFC3C__________
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002EFC3C___________
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
class sead::Vector4f
{
public:
    f32 x; // 0
    f32 y; // 4
    f32 z; // 8
    f32 w; // C
};

// Draws compact emitters: 1024 random points per set, which its shader turns into particles.
// 0x39aa8 bytes, as far as is known
class nw::eft::CompactRenderer
{
public:
    CompactRenderer(); // 002F0108
    void init(nw::eft::Renderer* renderer, nn::gr::ShaderBinary* shaderBinary, s32 vertexShaderIndex, s32 geometryShaderIndex); // 002EFF20
    void initShader(nn::gr::ShaderBinary* shaderBinary, s32 vertexShaderIndex, s32 geometryShaderIndex); // 002EF934
    void initVertices(); // 002EFAE8
    u32* begin(u32* command); // 002F0010
    u32* end(u32* command); // 002F00D4
    u32* draw(u32* command, const sead::Matrix34f& emitterMatrix, const sead::Vector4f& time, const sead::Vector4f& scaleParam, const sead::Vector4f& scaleAnim, const sead::Vector4f& emitterVelocity, const sead::Vector4f& spreadVector, const sead::Vector4f& gravity, const sead::Vector4f& color, const sead::Vector4f& peakColor, const sead::Vector4f& endColor, const sead::Vector4f& colorAnim, const sead::Vector4f& alphaAnim, const sead::Vector4f& rotateZ, s32 endVertex, s32 startVertex, s32 vertexSetIndex); // 002EFC3C

    nw::eft::Renderer* mRenderer; // 0
    nn::gr::Shader mShader; // 4
    u8 unk128EC[0x70];
    nn::gr::BindSymbol mUserSymbol; // 1295C
    nn::gr::BindSymbol mProjSymbol; // 12964
    nn::gr::BindSymbol mViewSymbol; // 1296C
    nn::gr::BindSymbol mTimeSymbol; // 12974
    nn::gr::BindSymbol mScaleParamSymbol; // 1297C
    nn::gr::BindSymbol mScaleAnimSymbol; // 12984
    nn::gr::BindSymbol mEmitterVelocitySymbol; // 1298C
    nn::gr::BindSymbol mSpreadVectorSymbol; // 12994
    nn::gr::BindSymbol mGravitySymbol; // 1299C
    nn::gr::BindSymbol mColorSymbol; // 129A4
    nn::gr::BindSymbol mAlphaAnimSymbol; // 129AC
    nn::gr::BindSymbol mRotateZSymbol; // 129B4
    nn::gr::BindSymbol mPeakColorSymbol; // 129BC
    nn::gr::BindSymbol mEndColorSymbol; // 129C4
    nn::gr::BindSymbol mColorAnimSymbol; // 129CC
    nn::gr::BindSymbol mPointViewportSymbol; // 129D4
    nn::gr::BindSymbol mPointDistanceAttenuationSymbol; // 129DC
    sead::Vector4f mPositions[3072]; // 129E4
    sead::Vector4f mFirstRandoms[3072]; // 1E9E4
    sead::Vector4f mSecondRandoms[3072]; // 2A9E4
    u16 mIndices[1024]; // 369E4
    nn::gr::Vertex mVertices[3]; // 371E4
    nn::gr::IndexStream mIndexStream; // 38894
    u32 mShaderCommand[1024]; // 388A0
    s32 mShaderCommandSize; // 398A0
    u32 mResetCommand[128]; // 398A4
    s32 mResetCommandSize; // 39AA4
};

// 0x164 bytes, as far as is known
struct S_002EE870
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    nw::lyt::ResourceAccessor unk18; // 18
    u8 unk1C[0x24];
    s32 unk40; // 40
    s32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    s32 unk88; // 88
    s32 unk8C; // 8C
    f32 unk90; // 90
    f32 unk94; // 94
    f32 unk98; // 98
    f32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    f32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    f32 unkB4; // B4
    s32 unkB8; // B8
    s32 unkBC; // BC
    f32 unkC0; // C0
    f32 unkC4; // C4
    f32 unkC8; // C8
    f32 unkCC; // CC
    s32 unkD0; // D0
    s32 unkD4; // D4
    f32 unkD8; // D8
    f32 unkDC; // DC
    f32 unkE0; // E0
    f32 unkE4; // E4
    s32 unkE8; // E8
    s32 unkEC; // EC
    f32 unkF0; // F0
    f32 unkF4; // F4
    f32 unkF8; // F8
    f32 unkFC; // FC
    s32 unk100; // 100
    s32 unk104; // 104
    f32 unk108; // 108
    f32 unk10C; // 10C
    f32 unk110; // 110
    f32 unk114; // 114
    s32 unk118; // 118
    s32 unk11C; // 11C
    f32 unk120; // 120
    f32 unk124; // 124
    f32 unk128; // 128
    f32 unk12C; // 12C
    s32 unk130; // 130
    s32 unk134; // 134
    s32 unk138; // 138
    f32 unk13C; // 13C
    f32 unk140; // 140
    f32 unk144; // 144
    s32 unk148; // 148
    s32 unk14C; // 14C
    f32 unk150; // 150
    f32 unk154; // 154
    f32 unk158; // 158
    f32 unk15C; // 15C
    nw::lyt::ResourceAccessor unk160; // 160
};

// 0x8 bytes, as far as is known
struct S_002EF63C_2A8
{
    u8 unk0[0x4];
    S_002EF63C_2A8_4* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002EF63C_28C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002EF5C0_28C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// For emitters whose particles are never kept: the shader works out each one from random vertices and the time.
// 0x4 bytes, as far as is known
class nw::eft::EmitterCompactCalc
{
public:
    virtual u32* calcAndDraw(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum); // 002EEB64 v00
    u32* makeRenderStateCommand(u32* command, nw::eft::EmitterInstance* emitter); // 002EE870
    u32* calcAndDrawBody(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum); // 002EEB68

};

namespace nw { namespace eft { f32 getRandomRate(); } } // 0021F18C
namespace nw { namespace eft { void fillRandomVertices(sead::Vector4f* vertices); } } // 002EF778
void func_002EF928(s32* a0); // 002EF928

extern sead::Vector4f sPointViewport;
