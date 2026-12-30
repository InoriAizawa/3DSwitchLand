#pragma once

#include "Library/Eft/EditorModelParts.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/DirectTextureCtr.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002E9800_20;
struct S_002E9800_3C;
struct S_002E98B0_114;
struct S_002E98B0_220;
struct S_002E98B0__130;
struct S_002E98B0__234;
struct S_002E98B0__2A0;
struct S_002E98B0__30C;
struct S_002E98B0__378;
struct S_002E98B0__3E4;
struct S_002E98B0__430;
struct S_002E98B0__4C;
struct S_002E98B0__788;
struct S_002E98B0__7D4;
struct S_002E98B0__98;
struct S_002EB3A8;
struct S_002EBB98;
struct S_002F0344;
namespace nw { namespace eft { class Editor; } }
namespace nw { namespace eft { class EditorCamera; } }
namespace nw { namespace eft { class EditorEmitterSet; } }
namespace nw { namespace eft { class EditorEmitterSetList; } }
namespace nw { namespace eft { class EditorModel; } }
namespace nw { namespace eft { class EditorPreview; } }
namespace nw { namespace eft { class EditorSettings; } }
namespace nw { namespace eft { class EditorTexture; } }
namespace nw { namespace eft { class EmitterController; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterRandom; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class PtclInstance; } }
namespace nw { namespace eft { class System; } }

// 0xb4 bytes, as far as is known
class nw::eft::EditorCamera
{
public:
    void reset(); // 002EBC14

    sead::LookAtCamera mCamera; // 0
    f32* mPositionMax; // 58
    u8 unk5C[0xc];
    sead::Vector3f mTarget; // 68
    u8 unk74[0x40];
};

// The three values are nw::eft::EmitterInstance's fields from offset 78 on.
// 0x8 bytes, as far as is known
class nw::eft::EmitterRandom
{
public:
    EmitterRandom(); // 002E43F8

    u16 mVelocityIndex; // 0
    u16 mPositionIndex; // 2
    s32 mRandom; // 4
};

// 0x38 bytes, as far as is known
class nw::eft::EditorTexture
{
public:
    EditorTexture(); // 002E9D54

    s32 unk0; // 0
    u8 unk4[0x10];
    s32 unk14; // 14
    u8 unk18[0x8];
    u8 unk20; // 20
    u8 unk21[0x3];
    sead::DirectTextureCtr mTexture; // 24
};

// 0x228 bytes, as far as is known
class nw::eft::EditorPreview
{
public:
    EditorPreview(sead::Heap* heap, nw::eft::EditorSettings* settings, nw::eft::EditorEmitterSetList* emitterSetList); // 002E98B0
    void reset(bool isResetAll); // 002E9800

    s32 unk0; // 0
    sead::Heap* mHeap; // 4
    nw::eft::EditorEmitterSetList* mEmitterSetList; // 8
    nw::eft::EditorModel* mModels[5]; // C
    s32 mActiveModelNum; // 20
    nw::eft::EditorModel* mActiveModels[5]; // 24
    sead::FixedSafeString<256> mEditorText; // 38
    sead::Color4f mColor; // 144
    nw::eft::EditorTexture mTexture; // 154
    nw::eft::EditorSettings* mSettings; // 18C
    u8 unk190[0x30];
    s32 unk1C0; // 1C0
    s32 mMoveAngle; // 1C4
    s32 mMoveAngleSpeed; // 1C8
    f32 mMoveRadius; // 1CC
    sead::Matrix34f mMatrix; // 1D0
    u8 unk200[0x10];
    sead::Vector3f mTrans; // 210
    u8 unk21C[0xc];
};

// 0x100 bytes, as far as is known
struct S_002E9800_3C
{
    u8 unk0; // 0
    u8 unk1[0xfe];
    u8 unkFF; // FF
};

// 0x100 bytes, as far as is known
struct S_002E98B0_114
{
    u8 unk0; // 0
    u8 unk1[0xfe];
    u8 unkFF; // FF
};

// 0x40 bytes, as far as is known
struct S_002E98B0_220
{
    u8 unk0; // 0
    u8 unk1[0x3e];
    u8 unk3F; // 3F
};

// 0x1c bytes, as far as is known
struct S_002EB3A8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    u8 unk14[0x8];
};

// A running emitter.
// 0xb4 bytes, as far as is known
class nw::eft::EmitterInstance
{
public:
    EmitterInstance(); // 002EBC00

    s32 mFrame; // 0
    s32 mIntervalTimer; // 4
    s32 mGroupId; // 8
    nw::eft::EmitterSet* mEmitterSet; // C
    nw::eft::EmitterController* mController; // 10
    s32 mCreateId; // 14
    sead::Matrix34f mMatrixRT; // 18
    sead::Matrix34f mMatrixSRT; // 48
    u16 mVelocityRandomIndex; // 78
    u16 mPositionRandomIndex; // 7A
    s32 mRandom; // 7C
    s32 mInterval; // 80
    f32 mFade; // 84
    s32 mStopFrame; // 88
    s32 mStopState; // 8C
    s32 mRestLife; // 90
    s32 mLoopFrame; // 94
    s32 mVertexSetIndex; // 98
    nw::eft::EmitterInstance* mPrev; // 9C
    nw::eft::EmitterInstance* mNext; // A0
    void* mCalc; // A4
    nw::eft::EmitterData* mData; // A8
    nw::eft::PtclInstance* mParticles; // AC
    nw::eft::PtclInstance* mChildren; // B0
};

// 0xc bytes, as far as is known
struct S_002E98B0__4C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__98
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__130
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__234
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__30C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__378
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__3E4
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__2A0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__430
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__788
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002E98B0__7D4
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2f8 bytes, as far as is known
class nw::eft::EditorEmitterSetList
{
public:
    EditorEmitterSetList(sead::Heap* heap, nw::eft::System* system, nw::eft::Editor* editor, s32 resourceIndex); // 002E9C4C
    void initTexts(); // 002E9A24

    s32 unk0; // 0
    sead::Heap* mHeap; // 4
    nw::eft::EditorEmitterSet* mEmitterSets[64]; // 8
    nw::eft::System* mSystem; // 108
    nw::eft::Editor* mEditor; // 10C
    sead::FixedSafeString<256> mEditorText; // 110
    sead::FixedSafeString<64> mName; // 21C
    sead::FixedSafeString<128> mUnusedText; // 268
    s32 mResourceIndex; // 2F4
};

// Made by the effect editor for its 64 emitter sets, with five values each; what they are for doesn't show, since nothing reads them.
// 0x520 bytes, as far as is known
struct S_002EBB98
{
    nw::eft::EditorEmitterSetList* mEmitterSetList; // 0
    nw::eft::System* mSystem; // 4
    u8 unk8; // 8
    u8 unk9[0x3];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 mResourceIndex; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 mEmitterSetValues[320]; // 20
};

// The texts tell the editor on the PC the limits of its controls: "Off" means the control can't be used, "Plus" that it starts at 0 or 1.
// 0xee4 bytes, as far as is known
class nw::eft::EditorSettings
{
public:
    EditorSettings(nw::eft::Editor* editor); // 002EDFE0

    nw::eft::Editor* mEditor; // 0
    sead::Matrix34f mEditorMatrix; // 4
    u8 unk34[0x4];
    f32 mPositionMax; // 38
    f32 mValueMax; // 3C
    f32 mRatioMax; // 40
    f32 mOtherValueMax; // 44
    s32 mCountMax; // 48
    sead::FixedSafeString<64> mPositionText; // 4C
    sead::FixedSafeString<64> mPositionPlusText; // 98
    sead::FixedSafeString<64> mRatioText; // E4
    sead::FixedSafeString<64> mRatioPlusText; // 130
    sead::FixedSafeString<64> mSmallRatioText; // 17C
    sead::FixedSafeString<96> mRatioMenuText; // 1C8
    sead::FixedSafeString<96> mValueText; // 234
    sead::FixedSafeString<96> mValuePlusText; // 2A0
    sead::FixedSafeString<96> mOtherValueText; // 30C
    sead::FixedSafeString<96> mOtherValuePlusText; // 378
    sead::FixedSafeString<64> mCountText; // 3E4
    sead::FixedSafeString<64> mCountPlusText; // 430
    sead::FixedSafeString<64> mPositionOffText; // 47C
    sead::FixedSafeString<64> mPositionPlusOffText; // 4C8
    sead::FixedSafeString<64> mRatioPlusOffText; // 514
    sead::FixedSafeString<96> mValueOffText; // 560
    sead::FixedSafeString<96> mValuePlusOffText; // 5CC
    sead::FixedSafeString<64> mOtherValueOffText; // 638
    sead::FixedSafeString<96> mOtherValuePlusOffText; // 684
    sead::FixedSafeString<64> mCountOffText; // 6F0
    sead::FixedSafeString<64> mCountPlusOffText; // 73C
    sead::FixedSafeString<64> mLargeCountText; // 788
    sead::FixedSafeString<64> mLargeCountPlusText; // 7D4
    sead::FixedSafeString<64> mLargeCountOffText; // 820
    sead::FixedSafeString<64> mLargeCountPlusOffText; // 86C
    sead::Vector3f mLightDirection; // 8B8
    sead::Color4f mLightDiffuse; // 8C4
    sead::Color4f mLightAmbient; // 8D4
    sead::Color4f mLightSpecular0; // 8E4
    sead::Color4f mLightSpecular1; // 8F4
    sead::Vector3f mHemisphereDirection; // 904
    sead::Color4f mHemisphereSkyColor; // 910
    sead::Color4f mHemisphereGroundColor; // 920
    f32 mHemisphereRate; // 930
    sead::Color4f mFogColor; // 934
    f32 mFogNear; // 944
    f32 mFogFar; // 948
    f32 mFogDensity; // 94C
    s32 unk950; // 950
    u8 unk954[0x30];
    sead::FixedSafeString<64> mIndexTexts[16]; // 984
    sead::FixedSafeString<64> mNumberTexts[2]; // E44
    nw::eft::EditorCamera* mCamera; // EDC
    f32 unkEE0; // EE0
};

// 0x4 bytes, as far as is known
struct S_002E9800_20
{
    u8 unk0[0x4];
};

// 0x190 bytes, as far as is known
struct S_002F0344
{
    sead::Heap* mHeap; // 0
    al::LayoutAllocator unk4; // 4
    al::LayoutAllocator unkC; // C
    sead::IDisposer unk14; // 14
    s32 unk24; // 24
    s32 unk28; // 28
    sead::IDisposer* unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    S_002F0344_38* unk38; // 38
    s32 unk3C; // 3C
    S_002F0344_38 unk40; // 40
    nw::eft::EditorSettings* mSettings; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
    s32 unk80; // 80
    u8 unk84[0xc];
    u8 unk90; // 90
    u8 unk91[0xf3];
    s32 unk184; // 184
    s32 unk188; // 188
    s32 unk18C; // 18C
};

S_002EBB98* func_002EBB98(S_002EBB98* a0, nw::eft::EditorEmitterSetList* a1, nw::eft::System* a2, s32 a3, s32 a4); // 002EBB98

extern f32 cColorElementMax;
extern f32 cColorElementMin;
