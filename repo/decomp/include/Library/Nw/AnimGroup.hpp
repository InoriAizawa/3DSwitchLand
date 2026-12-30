#pragma once

#include "Types.hpp"

namespace nw { namespace anim { class ResAnimGroup; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }

// What one kind of animation can change of a node: for each member where its value lies, in which object, and the value it has without an animation.
// 0x68 bytes, as far as is known
class nw::gfx::AnimGroup
{
public:
    AnimGroup(nw::anim::ResAnimGroup* resAnimGroup, nw::gfx::TransformNode* node, nw::os::IAllocator* allocator); // 00230624
    virtual ~AnimGroup(); // 002B3E74 v00
    s32 initialize(bool isCreateOriginalValues); // 0022F7FC
    static void addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::anim::ResAnimGroup* resAnimGroup, bool isCreateOriginalValues); // 002319EC

    nw::os::IAllocator* mAllocator; // 4
    nw::anim::ResAnimGroup* mResAnimGroup; // 8
    nw::os::IAllocator* mBlendOperationAllocator; // C
    void** mBlendOperationsBegin; // 10
    void** mBlendOperationsEnd; // 14
    u32 mBlendOperationCapacity; // 18
    nw::gfx::TransformNode* mNode; // 1C
    nw::os::IAllocator* mTargetIndexAllocator; // 20
    s32* mTargetIndicesBegin; // 24
    s32* mTargetIndicesEnd; // 28
    u32 mTargetIndexCapacity; // 2C
    nw::os::IAllocator* mTargetObjectAllocator; // 30
    void** mTargetObjectsBegin; // 34
    void** mTargetObjectsEnd; // 38
    u32 mTargetObjectCapacity; // 3C
    nw::os::IAllocator* mTargetAllocator; // 40
    void** mTargetsBegin; // 44
    void** mTargetsEnd; // 48
    u32 mTargetCapacity; // 4C
    nw::os::IAllocator* mOriginalValueAllocator; // 50
    void** mOriginalValues; // 54
    void** mOriginalValuesEnd; // 58
    u32 mOriginalValueCapacity; // 5C
    void* mTargetFilter; // 60
    bool mIsTargetWorldMatrix; // 64
    u8 unk65[0x3];
};
