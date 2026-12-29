#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_00231C50_170_24;
struct S_00231C50_170_34;
struct S_00231C50_28;
struct S_00231C50_28_C;
struct S_C_003D81F0_14;
struct S_C_003D81F0_14_0;
struct S_C_003D81F0_18;
struct S_C_003D81F0_1C;
struct S_C_003D81F0_224;
struct S_C_003D81F0_22C;
struct S_C_003D81F0_238;
struct S_C_003D81F0_240;
struct S_C_003D81F0_28;
struct S_C_003D81F0_28_C;
namespace nw { namespace anim { class ResAnimGroup; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class Light; } }
namespace nw { namespace gfx { class ParticleShape; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace math { class SinCosSample; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { class MoveArray; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x24 bytes, as far as is known
class nw::anim::ResAnimGroup
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    s32 mNameOffset; // 8
    s32 mType; // C
    s32 mMemberNum; // 10
    s32 mMembersOffset; // 14
    s32 mBlendOperationNum; // 18
    s32 mBlendOperationsOffset; // 1C
    s32 mEvaluationTiming; // 20
};

// 0x4 bytes, as far as is known
struct S_00231C50_170_34
{
    nw::gfx::Light* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00231C50_170_24
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00231C50_28
{
    u8 unk0[0xc];
    S_00231C50_28_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00231C50_28_C
{
    nw::gfx::AnimGroup* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003D81F0_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_18
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_1C
{
    nw::gfx::SceneNode* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_224
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_238
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_22C
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_C_003D81F0_28
{
    u8 unk0[0xc];
    S_C_003D81F0_28_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_28_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_14
{
    S_C_003D81F0_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D81F0_240
{
    nw::gfx::ParticleShape* unk0; // 0
};

// The first word is the allocator that the array itself comes from. The upper two bits of the capacity say whether the array can grow (1) or not (0).
// 0x14 bytes, as far as is known
class nw::ut::MoveArray
{
public:
    void pushBack(void* element); // 002428D0

    nw::os::IAllocator* mOwnerAllocator; // 0
    nw::os::IAllocator* mAllocator; // 4
    void** mBegin; // 8
    void** mEnd; // C
    u32 mCapacity; // 10
};

// The parent of models, lights, cameras and particle sets.
// 0x148 bytes, as far as is known
class nw::gfx::TransformNode : public nw::gfx::SceneNode
{
public:
    TransformNode(nw::os::IAllocator* allocator, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description); // 00231658
    ~TransformNode(); // 002A10CC
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338D4C v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 00231EAC v24
    s32 createCallbacks(nw::os::IAllocator* allocator); // 002A0DD0
    static nw::gfx::TransformNode* create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002A0F04
    static void addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 00231A90
    virtual sead::Matrix34f* getWorldMtx(); // 00338D58

    nw::gfx::CalculatedTransform mLocalTransform; // 4C
    sead::Matrix34f mWorldMatrix; // 8C
    nw::gfx::CalculatedTransform mWorldTransform; // BC
    sead::Matrix34f mInverseWorldMatrix; // FC
    u8 unk12C; // 12C
    u8 unk12D[0x3];
    nw::ut::MoveArray* mCallbacks; // 130
    u8 unk134; // 134
    u8 unk135[0x3];
    nw::gfx::SceneNodeDescription mTransformNodeDescription; // 138
};

inline nw::gfx::TransformNode::~TransformNode()
{
    nw::ut::MoveArray* callbacks = mCallbacks;
    if (callbacks) {
        void** begin = callbacks->mBegin;
        void** end = callbacks->mEnd;
        while (begin != end) {
            void* callback = *begin;
            s32 callbackAllocator = field<s32>(callback, 0x4);
            if (callbackAllocator != 0) {
                vcall<void>(callback, 0x4);
                vcall<void>(callbackAllocator, 0xC, (s32)callback);
            }
            begin = &begin[1];
        }
        void** elements = callbacks->mBegin;
        callbacks->mEnd = elements;
        nw::os::IAllocator* allocator = callbacks->mAllocator;
        if (allocator && elements) vcall<void>(allocator, 0xC, (s32)elements);
        nw::os::IAllocator* ownerAllocator = callbacks->mOwnerAllocator;
        vcall<void>(ownerAllocator, 0xC, (s32)callbacks);
        mCallbacks = NULL;
    }
}

extern nw::math::SinCosSample sNwSinCosTable[256];
