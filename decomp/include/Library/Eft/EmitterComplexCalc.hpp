#pragma once

#include "Library/Eft/EmitterSimpleCalc.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002E49F4_4;
struct S_002EC5D4;
struct S_002EC5D4_;
struct S_002ECBC8_118;
struct S_002ECBC8_FC;
namespace nw { namespace eft { class EmitterComplexCalc; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class PtclInstance; } }
namespace nw { namespace eft { class PtclStripe; } }

// 0x4 bytes, as far as is known
struct S_002EC5D4_
{
    s32 unk0; // 0
};

// 0x120 bytes, as far as is known
struct S_002ECBC8_118
{
    u8 unk0[0x11c];
    nw::eft::PtclInstance* unk11C; // 11C
};

// One particle.
// 0x124 bytes, as far as is known
class nw::eft::PtclInstance
{
public:
    PtclInstance(); // 002E9D7C

    sead::Vector3f mPosition; // 0
    sead::Vector3f mWorldPosition; // C
    sead::Vector3f mVelocity; // 18
    s32 mRotation[3]; // 24
    s32 mAngularVelocity[3]; // 30
    sead::Matrix34f mMatrixRT; // 3C
    sead::Matrix34f mMatrixSRT; // 6C
    f32 mAlpha; // 9C
    f32 mAlphaStartVelocity; // A0
    f32 mAlphaEndVelocity; // A4
    s32 mAlphaStartFrame; // A8
    s32 mAlphaEndFrame; // AC
    sead::Vector2f mScale; // B0
    sead::Vector2f mScaleStartVelocity; // B8
    sead::Vector2f mScaleEndVelocity; // C0
    s32 mScaleStartFrame; // C8
    s32 mScaleEndFrame; // CC
    sead::Vector2f mTextureOffset; // D0
    sead::Vector2f mTextureScale; // D8
    sead::Color4f mColor; // E0
    s32 mAge; // F0
    s32 mLife; // F4
    s32 mRandom; // F8
    s32 mChildEmissionTimer; // FC
    f32 mAlphaFluctuation; // 100
    f32 mScaleFluctuation; // 104
    sead::Vector3f mMoveDistance; // 108
    nw::eft::EmitterData* mData; // 114
    nw::eft::PtclInstance* mPrev; // 118
    nw::eft::PtclInstance* mNext; // 11C
    nw::eft::PtclStripe* mStripe; // 120
};

// 0xa0 bytes, as far as is known
struct S_002EC5D4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x4];
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    u8 unk3C[0x30];
    s32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    s32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    s32 unk8C; // 8C
    f32 unk90; // 90
    f32 unk94; // 94
    f32 unk98; // 98
    u8 unk9C[0x4];
};

// 0x4 bytes, as far as is known
struct S_002ECBC8_FC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002E49F4_4
{
    u8 unk0[0x4];
};

// For emitters whose particles have children, fields, fluctuation or a stripe.
// 0x4 bytes, as far as is known
class nw::eft::EmitterComplexCalc : public nw::eft::EmitterSimpleCalc
{
public:
    virtual u32* calcAndDraw(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum); // 002EDD04 v00
    u32* calcAndDrawChildren(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum); // 002EC5D4
    u32* calcAndDrawParticles(u32* command, nw::eft::EmitterInstance* emitter, s32* outParticleNum); // 002ED468
    u32* makeChildRenderStateCommand(u32* command, nw::eft::EmitterInstance* emitter); // 002ED8FC
    void calcStripeAndEmitChildren(nw::eft::EmitterInstance* emitter, nw::eft::PtclInstance* particle); // 002ECBC8

};

extern f32 sParticleVertexStarts[8];
extern f32 sBillboardVertexStarts[4];
