#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001678A8;
struct S_001678A8_28;
struct S_00167CA4;
struct S_001684E8_0;
struct S_001684E8_0_C;
struct S_001685DC_0;
namespace al { class LayoutAllocator; }
namespace al { class LiveActor; }
namespace al { class ModelCtr; }
namespace al { class ModelKeeper; }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResMaterial; } }

// 0x2c bytes, as far as is known
struct S_001678A8
{
    u8 unk0[0x28];
    S_001678A8_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001678A8_28
{
    al::ModelCtr* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00167CA4
{
    nw::gfx::ResGraphicsFileData* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001684E8_0
{
    u8 unk0[0xc];
    S_001684E8_0_C* unkC; // C
};

// 0x2d4 bytes, as far as is known
struct S_001685DC_0
{
    u8 unk0[0x118];
    s32 unk118; // 118
    s32 unk11C; // 11C
    u8 unk120[0x4];
    s32 unk124; // 124
    u8 unk128[0x30];
    s32 unk158; // 158
    u8 unk15C[0x4];
    s32 unk160; // 160
    u8 unk164[0x154];
    s32 unk2B8; // 2B8
    u8 unk2BC[0x14];
    s32 unk2D0; // 2D0
};

// 0xc4 bytes, as far as is known
struct S_001684E8_0_C
{
    u8 unk0[0xbc];
    s32 unkBC; // BC
    s32 unkC0; // C0
};

// 0x10 bytes, as far as is known
class al::ModelKeeper
{
public:
    ModelKeeper(); // 00243240
    void initResource(const char* archivePath, const char* animArchivePath, bool isFixedModel); // 00128E30
    void hide(); // 00129358
    void show(); // 00129394
    void updateAnim(); // 0012940C
    void createModel(s32 blendAnimMax, al::ModelCtr* original); // 00129470
    void initSilhouetteMaterial(); // 0023FC54
    void enableMaterialFog(); // 002431CC
    void setModelMtx(sead::Matrix34f* mtx); // 0027240C
    sead::Matrix34f* getJointMtxPtr(const char* jointName); // 002519A8
    s32 getParentJointIndex(s32 jointIndex); // 001DD0B8
    s32 findJointIndex(const char* jointName); // 0024EBCC
    sead::Matrix34f* getJointMtx(s32 jointIndex); // 0024B9A0

    al::ModelCtr* mModelCtr; // 0
    const char* mModelName; // 4
    u8 unk8[0x4];
    al::LiveActor* mSilhouetteModel; // C
};

namespace al { f32 calcModelBoundingRadius(al::LiveActor* actor); } // 001678A8
namespace al { s32 setupGraphicsFile(const char* name, nw::gfx::ResGraphicsFile* file, al::LayoutAllocator* allocator, u32 memoryArea, nw::gfx::ResGraphicsFile* shaderFile); } // 00167CA4
namespace al { void initShadowVolumeMaterial(al::ModelKeeper* modelKeeper); } // 001684E8
namespace al { void initShadowVolumeMaterialBack(nw::gfx::ResMaterial* material); } // 001685DC
namespace al { void initShadowVolumeMaterialFront(nw::gfx::ResMaterial* material); } // 00168758
