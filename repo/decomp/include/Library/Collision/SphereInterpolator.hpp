#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0025C1B8_0;
struct S_0025C204;
struct S_0025C32C_;
struct S_0025C3DC;
struct S_0025C74C_C;
class SoundListenerChanger;
namespace al { class AnimPlayerMat; }
namespace al { class AnimPlayerSimple; }
namespace al { class AnimPlayerSkl; }
namespace al { class ModelCtr; }
namespace al { class Resource; }
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ResBlendOperationData; } }
namespace nw { namespace gfx { class SkeletonUpdater; } }
namespace nw { namespace gfx { class WorldMatrixUpdater; } }
namespace nw { namespace ut { class ResDictionary; } }
namespace nw { namespace ut { class ResDictionaryNode; } }

// 0x30 bytes, as far as is known
struct S_0025C1B8_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0025C204
{
    nw::gfx::ResBlendOperationData* unk0; // 0
};

// 0x28 bytes, as far as is known
class nw::gfx::ResBlendOperationData
{
public:
    s32 mMode; // 0
    f32 mBlendColor[4]; // 4
    u8 unk14[0x10];
    u32 mPackedBlendColor; // 24
};

// 0x4 bytes, as far as is known
struct S_0025C32C_
{
    nw::ut::ResDictionary* unk0; // 0
};

// 0xc bytes, as far as is known
class nw::ut::ResDictionaryNode
{
public:
    s32 mRefBit; // 0
    u16 mLeftIndex; // 4
    u16 mRightIndex; // 6
    s32 mNameOffset; // 8
};

// 0xc bytes, as far as is known
struct S_0025C3DC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// During a demo the sounds are heard from the camera instead of from the player.
// 0x8 bytes, as far as is known
class SoundListenerChanger
{
public:
    SoundListenerChanger(); // 00275730
    void start(const char* environmentName); // 00262764
    void end(); // 0025C1B8

    const char* mPrevPoserName; // 0
    const char* mPrevEnvironmentName; // 4
};

// 0x38 bytes, as far as is known
class al::ModelCtr
{
public:
    ModelCtr(); // 00129724
    void clearAnimUpdated(); // 00128DE0
    al::Resource* getAnimResource(); // 00243E6C
    s32 getGfxResource(); // 00326778
    void calcSkeleton(bool isForced); // 00128FF4
    sead::Matrix34f* getBaseMtxPtr(); // 0025C74C

    const char* mArchivePath; // 0
    const char* mAnimArchivePath; // 4
    nw::gfx::Model* mGfxModel; // 8
    S_0025C74C_C* unkC; // C
    al::Resource* mResource; // 10
    al::Resource* mAnimResource; // 14
    nw::gfx::WorldMatrixUpdater* mWorldMatrixUpdater; // 18
    nw::gfx::SkeletonUpdater* mSkeletonUpdater; // 1C
    al::AnimPlayerSkl* mSklAnim; // 20
    al::AnimPlayerMat* mMatAnim; // 24
    al::AnimPlayerSimple* mMclAnim; // 28
    al::AnimPlayerSimple* mMtpAnim; // 2C
    al::AnimPlayerSimple* mMtsAnim; // 30
    al::AnimPlayerSimple* mVisAnim; // 34
};

// 0x18 bytes, as far as is known
class nw::ut::ResDictionary
{
public:
    u8 unk0[0xc];
    nw::ut::ResDictionaryNode unkC; // C
};

// 0xcc bytes, as far as is known
struct S_0025C74C_C
{
    u8 unk0[0x38];
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0x80];
    s32 unkC4; // C4
    s32 unkC8; // C8
};

namespace al { s32 setSoundEnvironment(const char* name, s32 fadeFrames); } // 0025C1D8
namespace nw { namespace gfx { void setBlendColor(nw::gfx::ResBlendOperationData** blendOperation, f32 r, f32 g, f32 b, f32 a); } } // 0025C204
namespace nw { namespace ut { nw::ut::ResDictionaryNode* findDictionaryNode(nw::ut::ResDictionary** dictionary, const char* name, s32 length); } } // 0025C32C
namespace nw { namespace gfx { void calcWorldTransformBasic(nw::gfx::WorldMatrixUpdater* updater, nw::gfx::CalculatedTransform* world, sead::Vector3f* worldScale, nw::gfx::CalculatedTransform* local, nw::gfx::CalculatedTransform* parentWorld, nw::gfx::CalculatedTransform* parentLocal); } } // 0025C3DC
