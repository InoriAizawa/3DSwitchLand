#pragma once

#include "Types.hpp"

struct S_0022E384_;
struct S_0022E3B4;
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResLookupTable; } }
namespace nw { namespace gfx { class ResReferenceLookupTable; } }

// 0x4 bytes, as far as is known
struct S_0022E384_
{
    nw::gfx::ResLookupTable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022E3B4
{
    nw::gfx::ResLookupTable* unk0; // 0
};

// For each kind of content, how much of it there is and the dictionary that finds it by name.
// 0x8c bytes, as far as is known
class nw::gfx::ResGraphicsFileData
{
public:
    u8 unk0[0x1c];
    s32 mModelNum; // 1C
    s32 mModelsOffset; // 20
    s32 mTextureNum; // 24
    s32 mTexturesOffset; // 28
    s32 mLookupTableSetNum; // 2C
    s32 mLookupTableSetsOffset; // 30
    s32 mMaterialNum; // 34
    s32 mMaterialsOffset; // 38
    s32 mShaderNum; // 3C
    s32 mShadersOffset; // 40
    s32 mCameraNum; // 44
    s32 mCamerasOffset; // 48
    s32 mLightNum; // 4C
    s32 mLightsOffset; // 50
    s32 mFogNum; // 54
    s32 mFogsOffset; // 58
    s32 mSceneNum; // 5C
    s32 mScenesOffset; // 60
    s32 mSkeletalAnimNum; // 64
    s32 mSkeletalAnimsOffset; // 68
    s32 mMaterialAnimNum; // 6C
    s32 mMaterialAnimsOffset; // 70
    s32 mVisibilityAnimNum; // 74
    s32 mVisibilityAnimsOffset; // 78
    s32 mCameraAnimNum; // 7C
    s32 mCameraAnimsOffset; // 80
    s32 mLightAnimNum; // 84
    s32 mLightAnimsOffset; // 88
};

// 0x10 bytes, as far as is known
class nw::gfx::ResReferenceLookupTable
{
public:
    u32 mTypeInfo; // 0
    s32 mSetNameOffset; // 4
    s32 mTableNameOffset; // 8
    s32 mTargetOffset; // C
};

// 0x4 bytes, as far as is known
class nw::gfx::ResLookupTable
{
public:
    u32 mTypeInfo; // 0
};

namespace nw { namespace gfx { void cleanupLookupTable(nw::gfx::ResLookupTable** table); } } // 0022E384
namespace nw { namespace gfx { s32 setupLookupTable(nw::gfx::ResLookupTable** table); } } // 0022E3B4
namespace nw { namespace gfx { s32 setupLookupTableReference(nw::gfx::ResReferenceLookupTable* reference, nw::gfx::ResGraphicsFileData* file); } } // 0022E400
