#pragma once

#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001D24E4;
struct S_001E61F4;
struct S_C_003D7054_24;
struct S_C_003D7054_28;
struct S_C_003D7054_2C;
struct S_C_003D7054_34;
namespace al { class ActorLightCtrl; }
namespace al { class ActorMaterialCtrl; }
namespace al { class AreaLight; }
namespace al { class ByamlIter; }
namespace al { class CommandListCache; }
namespace al { class ExecutorActorModelDrawModelCache; }
namespace al { class LightParam; }
namespace al { class MapLight; }
namespace al { class ModelDrawCache; }
namespace nw { namespace gfx { class Model; } }
namespace sead { class Color4f; }

// 0x4 bytes, as far as is known
struct S_001D24E4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D7054_24
{
    u8 unk0[0x4];
};

// The recorded commands of one model, and the light it is drawn with.
// 0xc bytes, as far as is known
class al::ModelDrawCache
{
public:
    nw::gfx::Model* mModel; // 0
    al::CommandListCache* mCommandListCache; // 4
    al::ActorLightCtrl* mLightCtrl; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D7054_2C
{
    al::ModelDrawCache* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003D7054_34
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003D7054_28
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E61F4
{
    s32 unk0; // 0
};

// Five colors with their alphas and a direction.
// 0x60 bytes, as far as is known
class al::LightParam
{
public:
    LightParam(const al::LightParam& other); // 0024E04C
    void load(const al::ByamlIter& iter); // 0024E0B0
    void copy(const al::LightParam& other); // 0024DAF4
    void init(const sead::Color4f& ambient, const sead::Color4f& diffuse, const sead::Color4f& specular0, const sead::Color4f& specular1, const sead::Color4f& constantColor5, const sead::Vector3f& direction, bool isCameraFollow); // 0024DA78

    f32 mColors[20]; // 0
    sead::Vector3f mDirection; // 50
    bool mIsCameraFollow; // 5C
    u8 unk5D[0x3];
};

// 0x64 bytes, as far as is known
class al::MapLight
{
public:
    MapLight(const char* name); // 001D4BBC
    MapLight(); // 001D4BD8
    void load(const al::ByamlIter& iter); // 001D4B54

    const char* mName; // 0
    al::LightParam mLight; // 4
};

// 0x128 bytes, as far as is known
class al::AreaLight
{
public:
    AreaLight(const char* name); // 001C5058
    AreaLight(); // 001C509C
    void load(const al::ByamlIter& iter); // 001C4F5C

    const char* mName; // 0
    s32 mInterpolateStep; // 4
    al::LightParam mPlayerLight; // 8
    al::LightParam mCharaLight; // 68
    al::LightParam mObjLight; // C8
};

// Draws all actors that share one model; the commands of each are recorded once and used again every frame.
// 0x38 bytes
class al::ExecutorActorModelDrawModelCache : public al::ExecutorActorModelDrawBase
{
public:
    ExecutorActorModelDrawModelCache(const char* name); // 001E08F4
    ~ExecutorActorModelDrawModelCache(); // 001E0924
    virtual void addModelNum(); // 001E07C0 v08
    virtual void createDrawers(); // 001E0568 v0C
    virtual void draw(); // 003356FC v10
    virtual void addModel(nw::gfx::Model* model, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl); // 001E07D0 v14
    virtual void removeModel(nw::gfx::Model* model); // 001E0754 v18
    void recordModel(al::ModelDrawCache* cache); // 00335494

    s32 mMaxCacheNum; // 24
    s32 mCacheNum; // 28
    al::ModelDrawCache** mCaches; // 2C
    s32 mMeshNum; // 30
    s32* mMeshIndices; // 34
};

// Which light an actor's model gets: that of the light area it is in (changed step by step) or, for terrain, one of its own.
// 0x2c bytes, as far as is known
class al::ActorLightCtrl
{
public:
    ActorLightCtrl(); // 001CAAA8
    void init(const ActorLightType& lightType, sead::Vector3f* transPtr, bool isCalcOnlyOnAppear); // 001CA3B4
    void updateOnAppear(al::ExecutorActorModelDrawBase* drawer); // 001CA884
    void update(al::ExecutorActorModelDrawBase* drawer); // 001CA990
    bool isSameLight(al::ActorLightCtrl* other); // 00332658
    bool setLight(); // 00332680
    void setAndSendLight(); // 00332730
    void updateInterpolation(al::ExecutorActorModelDrawBase* drawer); // 001CA3C8

    ActorLightType mLightType; // 0
    bool mIsBottomScreen; // 4
    u8 unk5[0x3];
    bool mIsCalcOnlyOnAppear; // 8
    u8 unk9[0x3];
    sead::Vector3f* mTransPtr; // C
    al::AreaLight* mAreaLight; // 10
    al::LightParam* mPreviousLight; // 14
    al::LightParam* mCurrentLight; // 18
    s32 mInterpolateStep; // 1C
    s32 mInterpolateCount; // 20
    al::MapLight* mMapLight; // 24
    u8 unk28[0x4];
};

namespace al { void setActorLightByType(const ActorLightType& lightType); } // 001D24E4
namespace al { void setDefaultActorLight(const ActorLightType& lightType); } // 001E61F4
