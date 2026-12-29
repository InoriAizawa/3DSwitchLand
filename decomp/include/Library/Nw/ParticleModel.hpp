#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimFrameController.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/C_003D91E8.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ModelDescription.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Types.hpp"

struct S_0022F354_;
struct S_0022F354_34;
struct S_0022F460_;
struct S_0022F460_34;
struct S_0022F54C;
struct S_00298C50_40;
struct S_0029AFE0;
struct S_0029B574;
struct S_0029B688;
struct S_0029BB34;
struct S_0029E618_1C;
struct S_0029E618_24;
struct S_0029E618_24_44;
struct S_0029ED54_;
struct S_0029ED54__0;
struct S_002A42C0;
struct S_002A4514__;
struct S_002A4514___0;
namespace nw { namespace gfx { class ParticleCollection; } }
namespace nw { namespace gfx { class ParticleModel; } }
namespace nw { namespace gfx { class ParticleModelDescription; } }
namespace nw { namespace gfx { class ParticleSet; } }
namespace nw { namespace gfx { class ParticleSetDescription; } }
namespace nw { namespace gfx { class ParticleShape; } }
namespace nw { namespace gfx { class ResParticleCollection; } }
namespace nw { namespace gfx { class ResParticleInitializer; } }
namespace nw { namespace gfx { class ResParticleModel; } }
namespace nw { namespace gfx { class ResParticleSet; } }
namespace nw { namespace gfx { class ResParticleShape; } }
namespace nw { namespace gfx { class ResParticleUpdater; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x4 bytes, as far as is known
struct S_0022F354_34
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022F354_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022F460_34
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022F460_
{
    nw::gfx::ParticleCollection* unk0; // 0
};

// 0x48 bytes, as far as is known
class nw::gfx::ResParticleSet
{
public:
    s32 mTypeInfo; // 0
    u8 unk4[0x14];
    u32 mFlags; // 18
    u8 unk1C[0xc];
    s32 mAnimGroupNum; // 28
    u8 unk2C[0x4];
    s32 mParticleCollectionOffset; // 30
    s32 mInitializerNum; // 34
    s32 mInitializersOffset; // 38
    s32 mUpdaterNum; // 3C
    s32 mUpdatersOffset; // 40
    s32 unk44; // 44
};

// 0x4 bytes, as far as is known
struct S_0029AFE0
{
    nw::gfx::ResParticleUpdater* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0029B574
{
    nw::gfx::ResParticleInitializer* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0029B688
{
    nw::gfx::ResParticleUpdater* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0029BB34
{
    nw::gfx::ResParticleInitializer* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_002A42C0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_0029E618_24_44
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
class nw::gfx::ResParticleShape
{
public:
    s32 mTypeInfo; // 0
};

// 0x4 bytes, as far as is known
struct S_0029ED54_
{
    S_0029ED54__0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0029ED54__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002A4514__
{
    S_002A4514___0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002A4514___0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00298C50_40
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nw::gfx::ResParticleCollection
{
public:
    s32 mCapacity; // 0
    s32 mStreamNum; // 4
    s32 mStreamsOffset; // 8
};

// 0x8 bytes, as far as is known
struct S_0029E618_1C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x78 bytes, as far as is known
struct S_0029E618_24
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    S_0029E618_24_44* unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
};

// 0x4 bytes, as far as is known
struct S_0022F54C
{
    s32 unk0; // 0
};

// A model whose shapes are particles.
// 0x270 bytes, as far as is known
class nw::gfx::ParticleModel : public nw::gfx::Model
{
public:
    ParticleModel();
    ~ParticleModel(); // 0029DF20
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338BF8 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 0029CCBC v24
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleModel* resource, nw::gfx::ParticleModelDescription* description); // 0029D0F8
    static void addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleModel* resource, nw::gfx::ParticleModelDescription* description); // 0029D20C
    static void getDeviceMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleModel* resource); // 0029D790
    static nw::gfx::ParticleModel* create(nw::gfx::TransformNode* parent, nw::gfx::ResParticleModel* resource, nw::gfx::ParticleModelDescription* description, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator); // 0029D84C

    s32 mMaxParticleSetNum; // 220
    s32 mParticleSetNum; // 224
    nw::os::IAllocator* mParticleSetAllocator; // 228
    nw::gfx::ParticleSet** mParticleSetsBegin; // 22C
    nw::gfx::ParticleSet** mParticleSetsEnd; // 230
    u32 mParticleSetCapacity; // 234
    s32 mParticleShapeNum; // 238
    nw::os::IAllocator* mParticleShapeAllocator; // 23C
    nw::gfx::ParticleShape** mParticleShapesBegin; // 240
    nw::gfx::ParticleShape** mParticleShapesEnd; // 244
    u32 mParticleShapeCapacity; // 248
    C_003D91E8 unk24C; // 24C
    nw::gfx::AnimFrameController mAnimFrameController; // 250
};

// 0x18 bytes, as far as is known
class nw::gfx::ParticleSetDescription : public nw::gfx::SceneNodeDescription
{
public:
    s32 mMaxInitializerNum; // 10
    s32 mMaxUpdaterNum; // 14
};

// 0x20 bytes, as far as is known
class nw::gfx::ParticleModelDescription : public nw::gfx::ModelDescription
{
public:
    s32 mMaxParticleSetNum; // 1C
};

namespace nw { namespace gfx { nw::gfx::ResParticleUpdater* cloneParticleUpdater(nw::gfx::ResParticleUpdater** resource, nw::os::IAllocator* allocator); } } // 0029AFE0
namespace nw { namespace gfx { nw::gfx::ResParticleInitializer* cloneParticleInitializer(nw::gfx::ResParticleInitializer** resource, nw::os::IAllocator* allocator); } } // 0029B574
namespace nw { namespace gfx { void addParticleUpdaterMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleUpdater** resource); } } // 0029B688
namespace nw { namespace gfx { void addParticleInitializerMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleInitializer** resource); } } // 0029BB34

extern u8 data_003D862C[];
extern u8 data_003D91E8[];
extern u8 data_003D921C[];
extern u8 data_00400000[];
