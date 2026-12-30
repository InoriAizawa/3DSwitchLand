#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Light.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_00231630_4;
struct S_00231630_4_0;
struct S_0029C320_;
struct S_0029C320__0;
namespace nw { namespace gfx { class FragmentLight; } }
namespace nw { namespace gfx { class ResFragmentLight; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x10 bytes, as far as is known
struct S_00231630_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// A node as it lies in a graphics file. The bits of its type say what kind of node it is; offsets count from where they stand.
// 0xb4 bytes, as far as is known
class nw::gfx::ResTransformNode
{
public:
    s32 mTypeInfo; // 0
    u32 mSignature; // 4
    u32 mRevision; // 8
    s32 mNameOffset; // C
    s32 mMetaDataNum; // 10
    s32 mMetaDataOffset; // 14
    u32 mFlags; // 18
    s32 unk1C; // 1C
    s32 mChildNum; // 20
    s32 mChildrenOffset; // 24
    s32 mAnimGroupNum; // 28
    s32 mAnimGroupsOffset; // 2C
    sead::Vector3f mScale; // 30
    sead::Vector3f mRotate; // 3C
    sead::Vector3f mTranslate; // 48
    sead::Matrix34f mLocalMtx; // 54
    sead::Matrix34f mWorldMtx; // 84
};

// 0x4 bytes, as far as is known
struct S_0029C320_
{
    S_0029C320__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0029C320__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00231630_4
{
    S_00231630_4_0* unk0; // 0
};

// A light that is worked out for each pixel.
// 0x188 bytes, as far as is known
class nw::gfx::FragmentLight : public nw::gfx::Light
{
public:
    FragmentLight();
    ~FragmentLight(); // 0029C99C
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338BEC v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 0029C1C8 v24
    static nw::gfx::FragmentLight* createDynamic(const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 0029C220
    s32 createOriginalValue(nw::os::IAllocator* allocator); // 0029C320
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, u32 nodeFlags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 0029C4A4
    static nw::gfx::FragmentLight* create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 0029C8D4

    sead::Vector3f mOriginalDirection; // 17C
};

namespace nw { namespace gfx { void destroyResFragmentLight(nw::os::IAllocator* allocator, nw::gfx::ResFragmentLight* resource); } } // 002306BC
namespace nw { namespace gfx { nw::gfx::ResFragmentLight* createResFragmentLight(nw::os::IAllocator* allocator, const char* name); } } // 0029C5BC

extern u8 data_00430C88[];
