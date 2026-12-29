#include "Library/Nw/AnimGroupParts.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::AnimGroup::AnimGroup(nw::anim::ResAnimGroup* resAnimGroup, nw::gfx::TransformNode* node, nw::os::IAllocator* allocator)
{
    mAllocator = allocator;
    mResAnimGroup = resAnimGroup;
    mBlendOperationAllocator = NULL;
    mBlendOperationsBegin = NULL;
    mBlendOperationsEnd = NULL;
    mBlendOperationCapacity = 0;
    mNode = node;
    mTargetIndexAllocator = NULL;
    mTargetIndicesBegin = NULL;
    mTargetIndicesEnd = NULL;
    mTargetIndexCapacity = 0;
    mTargetObjectAllocator = NULL;
    mTargetObjectsBegin = NULL;
    mTargetObjectsEnd = NULL;
    mTargetAllocator = NULL;
    mTargetObjectCapacity = 0;
    mTargetsBegin = NULL;
    mTargetsEnd = NULL;
    mOriginalValueAllocator = NULL;
    mTargetCapacity = 0;
    mOriginalValues = NULL;
    mOriginalValuesEnd = NULL;
    mTargetFilter = NULL;
    mOriginalValueCapacity = 0;
    mIsTargetWorldMatrix = false;
}

nw::gfx::AnimGroup::~AnimGroup()
{
    mOriginalValuesEnd = mOriginalValues;
    nw::os::IAllocator* originalValueAllocator = mOriginalValueAllocator;
    if (originalValueAllocator) {
        void** originalValues = mOriginalValues;
        if (originalValues) vcall<void>(originalValueAllocator, 0xC, (s32)originalValues);
    }
    mTargetsEnd = mTargetsBegin;
    nw::os::IAllocator* targetAllocator = mTargetAllocator;
    if (targetAllocator) {
        void** targetsBegin = mTargetsBegin;
        if (targetsBegin) vcall<void>(targetAllocator, 0xC, (s32)targetsBegin);
    }
    mTargetObjectsEnd = mTargetObjectsBegin;
    nw::os::IAllocator* targetObjectAllocator = mTargetObjectAllocator;
    if (targetObjectAllocator) {
        void** targetObjectsBegin = mTargetObjectsBegin;
        if (targetObjectsBegin) vcall<void>(targetObjectAllocator, 0xC, (s32)targetObjectsBegin);
    }
    mTargetIndicesEnd = mTargetIndicesBegin;
    nw::os::IAllocator* targetIndexAllocator = mTargetIndexAllocator;
    if (targetIndexAllocator) {
        s32* targetIndicesBegin = mTargetIndicesBegin;
        if (targetIndicesBegin) vcall<void>(targetIndexAllocator, 0xC, (s32)targetIndicesBegin);
    }
    mBlendOperationsEnd = mBlendOperationsBegin;
    nw::os::IAllocator* blendOperationAllocator = mBlendOperationAllocator;
    if (blendOperationAllocator) {
        void** blendOperationsBegin = mBlendOperationsBegin;
        if (blendOperationsBegin) vcall<void>(blendOperationAllocator, 0xC, (s32)blendOperationsBegin);
    }
}
