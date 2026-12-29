#pragma once

#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Eft/EmitterSetBackup.hpp"
#include "Library/Eft/PtclInstance.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_0021F2A4_420;
struct S_0021F2A4_86C;
struct S_0021F53C__0;
struct S_0021F53C__10;
struct S_0021F53C__4;
struct S_0021F53C__9C;
struct S_0021F53C__A0;
struct S_0021F53C__A8;
struct S_0021F53C__C;
struct S_0021F53C__C_1C8;
struct S_0021F5B0__F0;
struct S_0021FA04_0;
struct S_0021FA04_10;
struct S_0021FA04_114;
namespace nw { namespace eft { class Config; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class FieldCollisionData; } }
namespace nw { namespace eft { class FieldConvergenceData; } }
namespace nw { namespace eft { class FieldMagnetData; } }
namespace nw { namespace eft { class FieldPosAddData; } }
namespace nw { namespace eft { class FieldRandomData; } }
namespace nw { namespace eft { class FieldSpinData; } }
namespace nw { namespace eft { class PtclInstance; } }
namespace nw { namespace eft { class PtclStripe; } }
namespace nw { namespace eft { class Renderer; } }
namespace nw { namespace eft { class System; } }
namespace sead { class Matrix44f; }

// 0xc bytes, as far as is known
class nw::eft::FieldPosAddData
{
public:
    sead::Vector3f mAdd; // 0
};

// 0x10 bytes, as far as is known
class nw::eft::FieldConvergenceData
{
public:
    sead::Vector3f mPosition; // 0
    f32 mRate; // C
};

// 0xc bytes, as far as is known
class nw::eft::FieldCollisionData
{
public:
    u16 mType; // 0
    u16 mIsWorld; // 2
    f32 mHeight; // 4
    f32 mBounceRatio; // 8
};

// 0x14 bytes, as far as is known
class nw::eft::FieldMagnetData
{
public:
    f32 mPower; // 0
    sead::Vector3f mPosition; // 4
    s32 mAxisFlags; // 10
};

// 0x4 bytes, as far as is known
struct S_0021F2A4_86C
{
    u8 unk0[0x4];
};

// 0xa4 bytes, as far as is known
struct S_0021F53C__9C
{
    u8 unk0[0xa0];
    S_0021F53C__A0* unkA0; // A0
};

// 0x124 bytes, as far as is known
struct S_0021F2A4_420
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_002E9D7C unk8; // 8
    u8 unkF8[0x1c];
    s32 unk114; // 114
    u8 unk118[0xc];
};

// 0x4 bytes, as far as is known
struct S_0021FA04_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0021F5B0__F0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0021F53C__10
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1d4 bytes, as far as is known
struct S_0021F53C__A8
{
    u8 unk0[0x33];
    u8 unk33; // 33
    s32 unk34; // 34
    u8 unk38[0x38];
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
    u8 unk80[0x14];
    s32 unk94; // 94
    u8 unk98[0x94];
    s32 unk12C; // 12C
    s32 unk130; // 130
    u8 unk134[0x9c];
    f32 unk1D0; // 1D0
};

// 0x4 bytes, as far as is known
struct S_0021F53C__0
{
    u8 unk0[0x4];
};

// 0xa0 bytes, as far as is known
struct S_0021F53C__A0
{
    u8 unk0[0x9c];
    S_0021F53C__9C* unk9C; // 9C
};

// 0x6077c bytes, as far as is known
class nw::eft::Renderer
{
public:
    Renderer(sead::Heap* heap, s32 particleNum, nw::eft::System* system, nw::eft::Config* config); // 002EA9E0
    u32* beginRender(u32* command, const sead::Matrix44f& projection, const sead::Matrix34f& view, const sead::Matrix34f& billboardView); // 002EA170
    u32* renderStripe(u32* command, nw::eft::PtclStripe* stripe, s32 vertexNum); // 002EA290
    u32* endRender(u32* command); // 002EA8DC
    u32* useParticleShader(u32* command); // 00220060

    nw::eft::CompactRenderer mCompactRenderer; // 0
    sead::Heap* mHeap; // 39AA8
    nn::gr::Vertex mVertex; // 39AAC
    nn::gr::IndexStream mIndexStream; // 3A23C
    u8 unk3A248[0x4];
    nn::gr::Shader mShader; // 3A24C
    nn::gr::BindSymbol mProjSymbol; // 4CB34
    nn::gr::BindSymbol mViewSymbol; // 4CB3C
    nw::eft::System* mSystem; // 4CB44
    u8 unk4CB48[0x130b8];
    u32 mParticleCommand[600]; // 5FC00
    s32 mParticleCommandNum; // 60560
    u32 mEndCommand[128]; // 60564
    s32 mEndCommandNum; // 60764
    s32 mShaderType; // 60768
    u8 unk6076C[0x4];
    void* mQuadVertices; // 60770
    nn::gr::Texture* mLastTexture; // 60774
    u8 mLastCombinerType; // 60778
    u8 mLastBlendType; // 60779
    u8 mLastDepthTestType; // 6077A
    u8 unk6077B[0x1];
};

// 0x84 bytes, as far as is known
struct S_0021FA04_114
{
    u8 unk0[0x38];
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    f32 unk4C; // 4C
    u8 unk50[0x30];
    s32 unk80; // 80
};

// 0xc bytes, as far as is known
struct S_0021FA04_0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// How an emitter and its particles look and behave, from the effect file; percents count parts of a particle's life.
// 0x2f4 bytes, as far as is known
class nw::eft::EmitterData
{
public:
    s32 mCalcType; // 0
    u32 mFlags; // 4
    s32 mRandomSeed; // 8
    s32 mNameOffset; // C
    const char* mName; // 10
    nw::eft::ResTexture mTextureInfo; // 14
    s32 mTextureOffset; // 24
    nn::gr::Texture* mTexture; // 28
    bool mSendsParticleMatrix; // 2C
    bool mFollowsEmitter; // 2D
    bool mSendsEmitterMatrix; // 2E
    bool mIsGravityInWorld; // 2F
    bool mHasTextureAnim; // 30
    bool mSendsMoveDirection; // 31
    u8 mSphereDivideType; // 32
    bool mStopsEmittingInFade; // 33
    s32 mVolumeType; // 34
    sead::Vector3f mVolumeSize; // 38
    s32 mSweepStart; // 44
    s32 mSweepAngle; // 48
    f32 mOutwardSpeed; // 4C
    sead::Vector3f mDirection; // 50
    f32 mDirectionSpeed; // 5C
    f32 mRandomSpeedRatio; // 60
    sead::Vector3f mRandomVelocity; // 64
    s32 mEmissionStartFrame; // 70
    s32 mEmissionEndFrame; // 74
    s32 mInterval; // 78
    s32 mRandomInterval; // 7C
    s32 mEmissionNum; // 80
    s32 mParticleLife; // 84
    s32 mRandomParticleLife; // 88
    f32 mVelocityResistance; // 8C
    s32 mBlendType; // 90
    s32 mBillboardType; // 94
    s32 mDepthTestType; // 98
    sead::Vector3f mGravity; // 9C
    sead::Color4f mColors[3]; // A8
    sead::Vector3f mConstantColor; // D8
    s32 mColorStartPercent; // E4
    s32 mColorPeakPercent; // E8
    s32 mColorEndPercent; // EC
    s32 mColorRepeatNum; // F0
    f32 mAlpha; // F4
    f32 mAlphaStartChange; // F8
    f32 mAlphaEndChange; // FC
    s32 mAlphaStartPercent; // 100
    s32 mAlphaEndPercent; // 104
    sead::Vector2f mParticleScale; // 108
    sead::Vector2f mScaleStartChange; // 110
    sead::Vector2f mScaleEndChange; // 118
    s32 mScaleStartPercent; // 120
    s32 mScaleEndPercent; // 124
    f32 mRandomScaleRatio; // 128
    s32 mRotationType; // 12C
    s32 mFollowType; // 130
    s32 mCombinerType; // 134
    s32 mParticleRotation[3]; // 138
    s32 mRandomParticleRotation[3]; // 144
    s32 mAngularVelocity[3]; // 150
    s32 mRandomAngularVelocity[3]; // 15C
    sead::Vector2f mRotationCenter; // 168
    sead::Matrix34f mMatrixSRT; // 170
    sead::Matrix34f mMatrixRT; // 1A0
    f32 mFadeSpeed; // 1D0
    u16 mRandomPatternNum; // 1D4
    u8 mPatternColumnNum; // 1D6
    u8 unk1D7[0x1];
    sead::Vector2f mPatternSize; // 1D8
    u8 mPatterns[16]; // 1E0
    s16 mPatternInterval; // 1F0
    s16 mPatternNum; // 1F2
    u16 mChildFlags; // 1F4
    u16 mFieldFlags; // 1F6
    u16 mFluctuationFlags; // 1F8
    u16 mStripeFlags; // 1FA
    u8 unk1FC[0x2];
    u16 mFieldOffset; // 1FE
    u16 mFluctuationOffset; // 200
    u16 mStripeOffset; // 202
    u8 unk204[0x4];
    s32 mChildEmissionNum; // 208
    s32 mChildStartPercent; // 20C
    s32 mChildLife; // 210
    s32 mChildInterval; // 214
    f32 mChildVelocityInheritance; // 218
    f32 mChildOutwardSpeed; // 21C
    sead::Vector3f mChildRandomVelocity; // 220
    f32 mChildRandomOffset; // 22C
    s32 mChildBlendType; // 230
    s32 mChildBillboardType; // 234
    s32 mChildDepthTestType; // 238
    nw::eft::ResTexture mChildTextureInfo; // 23C
    s32 mChildTextureOffset; // 24C
    nn::gr::Texture* mChildTexture; // 250
    sead::Color4f mChildColor; // 254
    sead::Vector3f mChildConstantColor; // 264
    f32 mChildAlpha; // 270
    f32 mChildEndAlpha; // 274
    f32 mChildStartAlpha; // 278
    f32 mChildScaleInheritance; // 27C
    sead::Vector2f mChildScale; // 280
    s32 mChildRotationType; // 288
    s32 mChildRotation[3]; // 28C
    s32 mChildRandomRotation[3]; // 298
    s32 mChildAngularVelocity[3]; // 2A4
    s32 mChildRandomAngularVelocity[3]; // 2B0
    sead::Vector2f mChildRotationCenter; // 2BC
    sead::Vector3f mChildGravity; // 2C4
    s32 mChildFadeOutStartFrame; // 2D0
    s32 mChildFadeInFrameNum; // 2D4
    s32 mChildScaleStartFrame; // 2D8
    sead::Vector2f mChildEndScale; // 2DC
    sead::Vector2f mChildTextureScale; // 2E4
    s32 mChildCombinerType; // 2EC
    f32 mChildVelocityResistance; // 2F0
};

// 0x1d0 bytes, as far as is known
struct S_0021F53C__C
{
    u8 unk0[0x178];
    f32 unk178; // 178
    f32 unk17C; // 17C
    u8 unk180[0xc];
    s32 unk18C; // 18C
    s32 unk190; // 190
    s32 unk194; // 194
    f32 unk198; // 198
    u8 unk19C[0x24];
    s32 unk1C0; // 1C0
    s32 unk1C4; // 1C4
    S_0021F53C__C_1C8* unk1C8; // 1C8
    u8 unk1CC; // 1CC
    u8 unk1CD[0x3];
};

// 0x4 bytes, as far as is known
struct S_0021F53C__4
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0021F53C__C_1C8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
class nw::eft::FieldSpinData
{
public:
    s32 mRotation; // 0
    s32 mAxis; // 4
};

namespace nw { namespace eft { void calcColorAnim(nw::eft::EmitterData* data, nw::eft::PtclInstance* particle); } } // 0021F3C4
namespace nw { namespace eft { void* applyFieldPosAdd(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldPosAddData* data); } } // 0021F53C
namespace nw { namespace eft { void* applyFieldConvergence(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldConvergenceData* data); } } // 0021F574
namespace nw { namespace eft { void* applyFieldCollision(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldCollisionData* data); } } // 0021F5B0
namespace nw { namespace eft { void* applyFieldSpin(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldSpinData* data); } } // 0021F71C
namespace nw { namespace eft { void* applyFieldMagnet(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldMagnetData* data); } } // 0021F7EC
namespace nw { namespace eft { void* applyFieldRandom(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle, nw::eft::FieldRandomData* data); } } // 0021F878
namespace nw { namespace eft { void applyFluctuation(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle); } } // 0021F8FC
namespace nw { namespace eft { void calcTexturePattern(nw::eft::EmitterData* data, nw::eft::PtclInstance* particle); } } // 0021F980
namespace nw { namespace eft { void initializeParticle(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle); } } // 0021FA04
