#pragma once

#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00190F50__0;
struct S_00190F50__164;
struct S_00190F50__220;
struct S_00190F50__220_0;
struct S_00190F50__220_8;
struct S_00190F50__8;
struct S_00190F50___8;
struct S_0019134C__260;
struct S_0019134C__260_0;
struct S_00191B94__148;
struct S_00191B94__148_8;
struct S_00191B94__164;
struct S_00191DF4_28;
struct S_00191DF4_3C;
struct S_00192564;
struct S_00192564_;
struct S_00192564__0;
struct S_001BBE74_10;
struct S_001BBE74_10_0;
struct S_001BBE74__170;
struct S_001BBE74__8;
struct S_001BC2B8_0;
struct S_001BC2B8_170;
struct S_001BC2B8_220;
struct S_001BC2B8_220_8;
struct S_001BC2B8_8;
struct S_00254D94;
struct S_002A13C4;
struct S_002F36B0;
struct S_00334678_0;
struct S_C_003D6054_24;
struct S_C_003D6054_2C;
struct S_C_003D6054_34;
namespace al { class ActorLightCtrl; }
namespace al { class ActorMaterialCtrl; }
namespace al { class CommandListCache; }
namespace al { class ExecutorActorModelDraw; }
namespace al { class MaterialDrawEntry; }
namespace al { class MaterialDrawGroup; }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class Material; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class RenderContext; } }
namespace nw { namespace gfx { class ResFragmentLight; } }
namespace nw { namespace gfx { class ResImageLookupTable; } }
namespace nw { namespace gfx { class ResMesh; } }
namespace nw { namespace gfx { class ResModel; } }
namespace nw { namespace gfx { class ResShape; } }
namespace nw { namespace gfx { class ShaderContext; } }
namespace sead { class Vector4f; }

// 0xc bytes, as far as is known
struct S_00190F50__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_00190F50__220_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x4];
    s32 unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_0019134C__260_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_00190F50___8
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_002A13C4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00192564__0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00192564
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00192564_
{
    S_00192564__0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001BBE74_10
{
    S_001BBE74_10_0* unk0; // 0
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_001BBE74_10_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    al::ActorLightCtrl* unk8; // 8
    al::ActorLightCtrl* unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003D6054_34
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00191B94__164
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D6054_2C
{
    al::MaterialDrawGroup* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D6054_24
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00191DF4_28
{
    s32 unk0; // 0
    const char* unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_00254D94
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_002F36B0
{
    nw::gfx::Model* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00190F50__164
{
    nw::gfx::Material* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001BC2B8_220
{
    u8 unk0[0x8];
    S_001BC2B8_220_8* unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_001BC2B8_220_8
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0xc bytes, as far as is known
struct S_001BC2B8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xcc bytes, as far as is known
struct S_00190F50__8
{
    u8 unk0[0xc8];
    s32 unkC8; // C8
};

// 0xc bytes, as far as is known
struct S_00190F50__220
{
    S_00190F50__220_0* unk0; // 0
    u8 unk4[0x4];
    S_00190F50__220_8* unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_00190F50__220_8
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0019134C__260
{
    S_0019134C__260_0* unk0; // 0
};

// All meshes of one material, of every actor that is shown, sorted so that actors in the same light follow each other.
// 0x2c bytes, as far as is known
class al::MaterialDrawGroup
{
public:
    MaterialDrawGroup(const char* materialName, nw::gfx::Material* material, nw::gfx::ResMesh* mesh, nw::gfx::ResShape* shape, nw::gfx::RenderContext* renderContext, s32 modelNum, s32 meshNum); // 001BC474
    ~MaterialDrawGroup(); // 001BC608
    void add(nw::gfx::Model* model, nw::gfx::ResMesh* mesh, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl); // 001BC2B8
    void remove(nw::gfx::Model* model, nw::gfx::ResMesh* mesh); // 001BBE74
    void updateLight(al::ActorLightCtrl* lightCtrl); // 001BBFA4
    void draw(); // 0032F444

    const char* mMaterialName; // 0
    s32 mMeshNum; // 4
    s32 mMaxEntryNum; // 8
    s32 mEntryNum; // C
    al::MaterialDrawEntry** mEntries; // 10
    s32 mUpdateFlags; // 14
    s32 mAnimFlags; // 18
    nw::gfx::Material* mMaterial; // 1C
    nw::gfx::ResMesh* mMesh; // 20
    nw::gfx::RenderContext* mRenderContext; // 24
    al::CommandListCache* mCommandListCache; // 28
};

// 0xc bytes, as far as is known
struct S_00191B94__148
{
    u8 unk0[0x8];
    S_00191B94__148_8* unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_00191B94__148_8
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001BBE74__170
{
    s32 unk0; // 0
};

// 0xbc bytes, as far as is known
struct S_001BBE74__8
{
    u8 unk0[0xb8];
    s32 unkB8; // B8
};

// 0x4 bytes, as far as is known
struct S_001BC2B8_170
{
    s32 unk0; // 0
};

// 0xbc bytes, as far as is known
struct S_001BC2B8_8
{
    u8 unk0[0xb8];
    s32 unkB8; // B8
};

// 0x8 bytes, as far as is known
struct S_00191DF4_3C
{
    const char* unk0; // 0
    sead::SafeString* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00334678_0
{
    s32* unk0; // 0
};

// Draws all actors that share one model, material by material, so that a material's commands are sent only once for all of them.
// 0x38 bytes
class al::ExecutorActorModelDraw : public al::ExecutorActorModelDrawBase
{
public:
    ExecutorActorModelDraw(const char* name); // 001BED98
    ~ExecutorActorModelDraw(); // 001BEDC8
    virtual void addModelNum(); // 001BECB8 v08
    virtual void createDrawers(); // 001BE508 v0C
    virtual void draw(); // 0032FCE4 v10
    virtual void addModel(nw::gfx::Model* model, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl); // 001BED08 v14
    virtual void removeModel(nw::gfx::Model* model); // 001BEC38 v18
    virtual void updateLight(al::ActorLightCtrl* lightCtrl); // 001BECC8 v1C

    s32 mModelNum; // 24
    s32 mGroupNum; // 28
    al::MaterialDrawGroup** mGroups; // 2C
    s32 mMeshNum; // 30
    s32* mGroupIndices; // 34
};

// 0x4 bytes, as far as is known
class al::ActorMaterialCtrl
{
public:
    ActorMaterialCtrl(); // 001D8D78
    bool isExistCtrl(); // 00334664
    void update(); // 00334678

    u8 unk0[0x4];
};

// mLightKind: 0 directional, 1 a point light, 2 a spotlight. The distance attenuation is kept as the graphics chip's own floats.
// 0x134 bytes, as far as is known
class nw::gfx::ResFragmentLight
{
public:
    s32 mTypeInfo; // 0
    u32 mSignature; // 4
    u32 mRevision; // 8
    s32 mNameOffset; // C
    s32 mMetaDataNum; // 10
    s32 mMetaDataOffset; // 14
    u32 mFlags; // 18
    u8 unk1C[0x4];
    s32 mChildNum; // 20
    s32 mChildrenOffset; // 24
    s32 mAnimGroupNum; // 28
    s32 mAnimGroupsOffset; // 2C
    sead::Vector3f mScale; // 30
    sead::Vector3f mRotate; // 3C
    sead::Vector3f mTranslate; // 48
    sead::Matrix34f mLocalMtx; // 54
    sead::Matrix34f mWorldMtx; // 84
    bool mIsLightEnabled; // B4
    u8 unkB5[0x3];
    s32 mLightKind; // B8
    f32 mAmbientColor[4]; // BC
    f32 mDiffuseColor[4]; // CC
    f32 mSpecularColor0[4]; // DC
    f32 mSpecularColor1[4]; // EC
    u8 unkFC[0x10];
    sead::Vector3f mDirection; // 10C
    s32 mDistanceSamplerOffset; // 118
    s32 mAngleSamplerOffset; // 11C
    f32 mAttenuationStart; // 120
    f32 mAttenuationEnd; // 124
    u32 mDistanceAttenuationScale; // 128
    u32 mDistanceAttenuationBias; // 12C
    u8 unk130[0x4];
};

namespace nw { namespace gfx { void drawMesh(nw::gfx::ResMesh* mesh, nw::gfx::Model* model, nw::gfx::ShaderContext* shaderContext, nw::gfx::Model** lastModel, bool isUseIdentityMatrix); } } // 00190F50
namespace nw { namespace gfx { void sendMaterialWithShader(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::Material* material); } } // 0019134C
namespace nw { namespace gfx { void sendMaterialTextures(nw::gfx::Material* material); } } // 001913F0
namespace nw { namespace gfx { void sendMaterialFog(nw::gfx::Material* material, bool isForceFog); } } // 00191488
namespace nw { namespace gfx { void sendMaterialColors(nw::gfx::Material* material, s32 updateFlags, bool isUseLightColor); } } // 00191508
namespace nw { namespace gfx { void sendMaterialTextureCoordinators(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::Material* material); } } // 0019155C
namespace nw { namespace gfx { bool isMeshDrawnAfter(nw::gfx::ResMesh* meshA, nw::gfx::ResMesh* meshB, nw::gfx::ResModel* resModel, nw::gfx::Model* model); } } // 00191B94
namespace nw { namespace gfx { bool isExistTextureProjection(nw::gfx::Material* material); } } // 00191C8C
namespace nw { namespace gfx { void sendMeshShaderMode(nw::gfx::ShaderContext* shaderContext, nw::gfx::ResMesh* mesh, nw::gfx::ResShape* shape); } } // 00191CDC
namespace al { s32 calcMaterialGroupIndices(nw::gfx::ResModel* resModel, s32* outMeshNum, s32** outGroupIndices); } // 00192564
namespace nw { namespace gfx { void sendLightConstantColor(nw::gfx::Material* material); } } // 001926F0
namespace al { bool isInvalidFog(bool isForce); } // 001C2E84
namespace nw { namespace gfx { void sendLookupTable(nw::gfx::ResImageLookupTable* table, s32 tableType); } } // 00254144
namespace al { void rotateVector4(sead::Vector4f* out, const sead::Matrix34f& mtx, const sead::Vector4f& vec); } // 00254200
namespace nw { namespace gfx { void writeMatrixToCommand(f32* command, const sead::Matrix34f& mtx); } } // 00254D94
namespace nw { namespace gfx { void sendLightPosition(s32 lightIndex, sead::Vector4f* position); } } // 002A13C4
namespace nw { namespace gfx { void resetVertexUniforms(); } } // 002B38D0
namespace nw { namespace gfx { void sendModelMatrix(nw::gfx::Model* model, nw::gfx::Model** lastModel, bool isUseIdentityMatrix); } } // 002F36B0
namespace nw { namespace gfx { void sendMaterial(nw::gfx::Camera* camera, nw::gfx::ShaderContext* shaderContext, nw::gfx::Material* material); } } // 002F41B0

extern u32* sCommandPointer;
extern u32 sLookupTableAbsRegister;
extern u32 sLookupTableInputRegister;
extern u32 sLookupTableScaleRegister;
extern nw::gfx::ResImageLookupTable* sSentLookupTables[24];
