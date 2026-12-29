#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Types.hpp"

struct S_C_003D8034_54;
struct S_C_003D8034_54_0;
namespace nw { namespace gfx { class ParticleCollection; } }
namespace nw { namespace gfx { class ParticleInitializer; } }
namespace nw { namespace gfx { class ParticleSet; } }
namespace nw { namespace gfx { class ParticleSetDescription; } }
namespace nw { namespace gfx { class ParticleShape; } }
namespace nw { namespace gfx { class ParticleUpdater; } }
namespace nw { namespace gfx { class ResParticleInitializer; } }
namespace nw { namespace gfx { class ResParticleSet; } }
namespace nw { namespace gfx { class ResParticleUpdater; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x10 bytes, as far as is known
struct S_C_003D8034_54_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x18 bytes, as far as is known
class nw::gfx::ParticleInitializer
{
public:
    bool mIsResourceOwner; // 0
    u8 unk1[0x3];
    nw::gfx::ResParticleInitializer* mResource; // 4
    u8 unk8[0x4];
    s32 mResourceType; // C
    void* mTargetBuffers[2]; // 10
};

// 0x1c bytes, as far as is known
class nw::gfx::ParticleUpdater
{
public:
    bool mIsResourceOwner; // 0
    u8 unk1[0x3];
    nw::gfx::ResParticleUpdater* mResource; // 4
    s32 unk8; // 8
    s32 mResourceType; // C
    void* mTargetBuffers[2]; // 10
    bool mHasCurveTable; // 18
    u8 unk19[0x3];
};

// 0x20 bytes, as far as is known
class nw::gfx::ResParticleUpdater
{
public:
    s32 mTypeInfo; // 0
    bool mIsDynamic; // 4
    u8 unk5[0x3];
    s32 mTargetUsage; // 8
    s32 mCurveOffset; // C
    s32 mNameOffset; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0xc bytes, as far as is known
class nw::gfx::ResParticleInitializer
{
public:
    s32 mTypeInfo; // 0
    bool mIsDynamic; // 4
    u8 unk5[0x3];
    s32 mTargetUsage; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D8034_54
{
    S_C_003D8034_54_0* unk0; // 0
};

// A group of particles of one shape, with what sets up a new particle and what changes the living ones.
// 0x90 bytes, as far as is known
class nw::gfx::ParticleSet : public nw::gfx::SceneNode
{
public:
    ParticleSet(nw::os::IAllocator* allocator, nw::gfx::ResParticleSet* resource, nw::gfx::ParticleSetDescription* description); // 002997C0
    ~ParticleSet(); // 002998B8
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 003388F4 v08
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleSet* resource, nw::gfx::ParticleSetDescription* description); // 002988C0
    static nw::gfx::ParticleSet* create(nw::gfx::TransformNode* parent, nw::gfx::ResParticleSet* resource, nw::gfx::ParticleSetDescription* description, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, nw::gfx::ParticleShape* shape); // 00298C50

    nw::gfx::ParticleCollection* mParticleCollection; // 4C
    s32 unk50; // 50
    nw::os::IAllocator* mInitializerAllocator; // 54
    nw::gfx::ParticleInitializer* mInitializersBegin; // 58
    nw::gfx::ParticleInitializer* mInitializersEnd; // 5C
    u32 mInitializerCapacity; // 60
    nw::os::IAllocator* mUpdaterAllocator; // 64
    nw::gfx::ParticleUpdater* mUpdatersBegin; // 68
    nw::gfx::ParticleUpdater* mUpdatersEnd; // 6C
    u32 mUpdaterCapacity; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    u8 unk8C; // 8C
    u8 unk8D[0x3];
};

extern nw::ut::internal::RuntimeTypeInfo sParticleSetTypeInfo;
