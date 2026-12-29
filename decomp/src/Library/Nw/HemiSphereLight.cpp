#include "Library/Nw/ResHemiSphereLight.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/HemiSphereLight.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D8224[];

s32 nw::gfx::HemiSphereLight::initialize(nw::os::IAllocator* allocator)
{
    s32 result = nw::gfx::TransformNode::initialize(allocator) | 0;
    s32 nodeResult = result;
    if ((result & (s32)0x80000000) >= 0) {
        result = createOriginalValue(allocator) | nodeResult;
        s32 v5 = result;
        if ((result & (s32)0x80000000) >= 0) result = createAnimGroup(allocator) | v5;
    }
    return result;
}

s32 nw::gfx::HemiSphereLight::createOriginalValue(nw::os::IAllocator* allocator)
{
    s32 originalValue;
    s32 memory = vcall<s32>(allocator, 0x8, 0xE8, 4);
    if (memory == 0) {
        originalValue = 0;
    } else {
        nw::gfx::ResTransformNode* resource = mResource;
        copy<7>((void*)memory, resource);
        copy<5>((void*)(memory + 0x1C), &resource->unk1C);
        originalValue = memory;
        copy<5>((void*)(originalValue + 0x30), &resource->mScale);
        copy<4>((void*)(originalValue + 0x44), &resource->mRotate.z);
        nn::math::MTX34Copy((sead::Matrix34f*)(originalValue + 0x54), &resource->mLocalMtx);
        nn::math::MTX34Copy((sead::Matrix34f*)(originalValue + 0x84), &resource->mWorldMtx);
        field<u8>(originalValue, 0xB4) = field<u8>(resource, 0xB4);
        field<u8>(originalValue, 0xB5) = field<u8>(resource, 0xB5);
        field<u8>(originalValue, 0xB6) = field<u8>(resource, 0xB6);
        field<u8>(originalValue, 0xB7) = field<u8>(resource, 0xB7);
        copy<4>((void*)(originalValue + 0xB8), (u8*)resource + 0xB8);
        copy<4>((void*)(originalValue + 0xC8), (u8*)resource + 0xC8);
        copy<3>((void*)(originalValue + 0xD8), (u8*)resource + 0xD8);
        field<f32>(originalValue, 0xE4) = field<f32>(resource, 0xE4);
    }
    mOriginalValue = (void*)originalValue;
    copy<9>(&mOriginalTransform, &mResource->mScale);
    return 0;
}

void nw::gfx::HemiSphereLight::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResHemiSphereLight* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup)
{
    s32 b30[1];
    s32 b8[1];
    field<s32>(b8, 0x0) = flags;
    s32 alignment = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x17C;
    nw::gfx::TransformNode::addInitializeMemorySize(calculator, resource, field<s32>(b8, 0x0), maxCallbackNum, maxChildNum, maxAnimObjectNumPerGroup);
    s32 alignment2 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 0xE8;
    nw::os::MemorySizeCalculator* animGroupNum = (nw::os::MemorySizeCalculator*)field<u8>(b8, 0x1);
    if (animGroupNum) {
        animGroupNum = (nw::os::MemorySizeCalculator*)resource->mAnimGroupNum;
        if ((s32)animGroupNum > 0) {
            nw::anim::ResAnimGroup* resAnimGroup = NULL;
            field<u8>(b30, 0x0) = (s32)resAnimGroup;
            s32 animGroupsOffset = resource->mAnimGroupsOffset;
            nw::anim::ResAnimGroup* resAnimGroup2 = animGroupsOffset == 0 ? resAnimGroup : (nw::anim::ResAnimGroup*)((u8*)resource + animGroupsOffset + 0x2C);
            if (!resAnimGroup2) {
                resAnimGroup = NULL;
            } else {
                s32 v2 = field<s32>(resAnimGroup2, 0x28);
                if (v2 != 0) resAnimGroup = (nw::anim::ResAnimGroup*)((u8*)resAnimGroup2 + v2 + 0x28);
            }
            field<u8>(b30, 0x0) = 1;
            s32 alignment3 = calculator->mAlignment;
            calculator->mSize = (s32)((s32)(calculator->mSize + alignment3) - 1 & ~(alignment3 - 1)) + 0x68;
            animGroupNum = calculator;
            nw::gfx::AnimGroup::addInitializeMemorySize(animGroupNum, resAnimGroup, field<s8>(b30, 0x0));
        }
    }
}

nw::gfx::HemiSphereLight* nw::gfx::HemiSphereLight::create(nw::gfx::TransformNode* parent, nw::gfx::ResHemiSphereLight* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneNode** childSlot;
    nw::gfx::SceneNode* child;
    nw::gfx::ResHemiSphereLight* checkedResource = resource;
    if (!checkedResource || (0x40000122 & ~checkedResource->mTypeInfo) != 0) checkedResource = NULL;
    nw::gfx::ResHemiSphereLight* resHemiSphereLight2 = checkedResource;
    nw::gfx::TransformNode* memory = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x17C, 4);
    if (memory) {
        new (memory) nw::gfx::TransformNode(allocator, resHemiSphereLight2, description);
        field<s32>(memory, 0x148) = 0;
        field<s32>(memory, 0x0) = (s32)data_003D8224;
        field<s32>(memory, 0x170) = 0;
        field<s32>(memory, 0x174) = 0;
        field<s32>(memory, 0x178) = 0;
    }
    nw::gfx::TransformNode* light = memory;
    ((void (*)(s32, s32))field<s32>(field<s32>(memory, 0x0), 0x24))((s32)light, (s32)allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || (parent2 != light && !parent2->isDescendantOf(light))) && !light->mParent) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 isAttached = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    isAttached = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 newMemory = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildren = newMemory;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 newChild = newChildren;
                        do {
                            s32 newChildSlot = newChild;
                            if (newChildSlot != 0) child = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (newChildSlot != 0) field<s32>(newChild, 0x0) = (s32)child;
                            newChild += 4;
                        } while (childrenBegin != childrenEnd);
                        childrenBegin = parent->mChildrenBegin;
                        childNum = (s32)((u8*)parent->mChildrenEnd + -(s32)childrenBegin) >> 2;
                    }
                    if (childrenBegin) {
                        nw::os::IAllocator* childrenAllocator2 = parent->mChildrenAllocator;
                        vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin);
                    }
                    parent->mChildrenBegin = (nw::gfx::SceneNode**)newChildren;
                    parent->mChildrenEnd = (nw::gfx::SceneNode**)(newChildren + (childNum << 2));
                    parent->mChildrenCapacity = parent->mChildrenCapacity & (s32)0xC0000000 | newCapacity;
                    isAttached = 1;
                } else {
                    isAttached = 0;
                }
                if (isAttached == 0) goto L7A;
            }
            childSlot = parent->mChildrenEnd;
            if (childSlot) *childSlot = light;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        L7A:;
            if (isAttached != 0) light->mParent = parent->mChildrenOwner;
        }
    }
    return (nw::gfx::HemiSphereLight*)light;
}

nw::gfx::HemiSphereLight::~HemiSphereLight()
{
    destroyOriginalValue();
    nw::gfx::ResTransformNode* dynamicResource = mDynamicResource;
    if (dynamicResource) {
        s32 nameOffset = dynamicResource->mNameOffset;
        nw::os::IAllocator* dynamicResourceAllocator = mDynamicResourceAllocator;
        if (nameOffset != 0) {
            s32 name = (s32)((u8*)dynamicResource + nameOffset + 0xC);
            if ((s32)((u8*)dynamicResource + nameOffset + 0xC) != 0) {
                if (nameOffset == 0) name = 0;
                vcall<void>(dynamicResourceAllocator, 0xC, name);
            }
        }
        vcall<void>(dynamicResourceAllocator, 0xC, (s32)dynamicResource);
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::HemiSphereLight::getRuntimeTypeInfo()
{
    return &sHemiSphereLightTypeInfo;
}
