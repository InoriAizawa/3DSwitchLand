#include "Library/Nw/ResAmbientLight.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AmbientLight.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003D80A0[];
extern u8 data_00430C8C[];

s32 nw::gfx::AmbientLight::initialize(nw::os::IAllocator* allocator)
{
    s32 result = nw::gfx::TransformNode::initialize(allocator) | 0;
    s32 v3 = result;
    if ((result & (s32)0x80000000) >= 0) {
        result = createOriginalValue(allocator) | v3;
        s32 v5 = result;
        if ((result & (s32)0x80000000) >= 0) result = createAnimGroup(allocator) | v5;
    }
    return result;
}

nw::gfx::AmbientLight* nw::gfx::AmbientLight::createDynamic(const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::os::IAllocator* resLightAllocator;
    s32 unownedResLight;
    nw::gfx::ResAmbientLight* resLight = nw::gfx::createResAmbientLight(allocator, NULL);
    nw::gfx::TransformNode* light = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x17C, 4);
    s32 isCreated = 0;
    s32 zero_ = isCreated;
    if (light) {
        isCreated = 1;
        nw::gfx::ResAmbientLight* ownedResLight = resLight;
        resLight = (nw::gfx::ResAmbientLight*)zero_;
        resLightAllocator = allocator;
        new (light) nw::gfx::TransformNode(allocator, ownedResLight, description);
        field<s32>(light, 0x148) = zero_;
        field<s32>(light, 0x0) = (s32)data_003D80A0;
        field<s32>(light, 0x170) = zero_;
        field<s32>(light, 0x174) = (s32)ownedResLight;
        field<s32>(light, 0x178) = (s32)resLightAllocator;
        unownedResLight = zero_;
    }
    nw::gfx::TransformNode* result = light;
    if (isCreated != 0) {
        s32 leftResLight = unownedResLight;
        if (leftResLight != 0) {
            s32 leftNameOffset = field<s32>(leftResLight, 0xC);
            nw::os::IAllocator* iAllocator = resLightAllocator;
            if (leftNameOffset != 0) {
                s32 leftName = leftNameOffset + leftResLight + 0xC;
                if (leftNameOffset + leftResLight + 0xC != 0) {
                    if (leftNameOffset == 0) leftName = zero_;
                    vcall<void>(iAllocator, 0xC, leftName);
                }
            }
            vcall<void>(iAllocator, 0xC, leftResLight);
        }
    }
    result->initialize(allocator);
    nw::gfx::ResAmbientLight* leftResLight2 = resLight;
    if (leftResLight2) {
        s32 nameOffset = leftResLight2->mNameOffset;
        if (nameOffset != 0) {
            s32 name = (s32)((u8*)leftResLight2 + nameOffset + 0xC);
            if ((s32)((u8*)leftResLight2 + nameOffset + 0xC) != 0) {
                s32 v16 = nameOffset;
                if (v16 != 0) nameOffset = name;
                if (v16 == 0) nameOffset = zero_;
                vcall<void>(allocator, 0xC, nameOffset);
            }
        }
        vcall<void>(allocator, 0xC, (s32)leftResLight2);
    }
    return (nw::gfx::AmbientLight*)result;
}

s32 nw::gfx::AmbientLight::createOriginalValue(nw::os::IAllocator* allocator)
{
    s32 newValue;
    s32 newMemory = vcall<s32>(allocator, 0x8, 0xD0, 4);
    if (newMemory == 0) {
        newValue = 0;
    } else {
        nw::gfx::ResTransformNode* resource = mResource;
        copy<7>((void*)newMemory, resource);
        copy<5>((void*)(newMemory + 0x1C), &resource->unk1C);
        newValue = newMemory;
        copy<5>((void*)(newValue + 0x30), &resource->mScale);
        copy<4>((void*)(newValue + 0x44), &resource->mRotate.z);
        nn::math::MTX34Copy((sead::Matrix34f*)(newValue + 0x54), &resource->mLocalMtx);
        nn::math::MTX34Copy((sead::Matrix34f*)(newValue + 0x84), &resource->mWorldMtx);
        field<u8>(newValue, 0xB4) = field<u8>(resource, 0xB4);
        field<u8>(newValue, 0xB5) = field<u8>(resource, 0xB5);
        field<u8>(newValue, 0xB6) = field<u8>(resource, 0xB6);
        field<u8>(newValue, 0xB7) = field<u8>(resource, 0xB7);
        copy<4>((void*)(newValue + 0xB8), (u8*)resource + 0xB8);
        field<s32>(newValue, 0xC8) = field<s32>(resource, 0xC8);
        field<u8>(newValue, 0xCC) = field<u8>(resource, 0xCC);
        field<u8>(newValue, 0xCD) = field<u8>(resource, 0xCD);
        field<u8>(newValue, 0xCE) = field<u8>(resource, 0xCE);
        field<u8>(newValue, 0xCF) = field<u8>(resource, 0xCF);
    }
    mOriginalValue = (void*)newValue;
    copy<9>(&mOriginalTransform, &mResource->mScale);
    return 0;
}

nw::gfx::ResAmbientLight* nw::gfx::createResAmbientLight(nw::os::IAllocator* allocator, const char* name)
{
    u32 copyLength;
    void* nameBuffer;
    s32 clearPos = vcall<s32>(allocator, 0x8, 0xD0, 4);
    s32 resource = clearPos;
    s32 i = 0xD0;
    do {
        i--;
        field<u8>(clearPos, 0x0) = 0;
        clearPos++;
    } while (i != 0);
    field<s32>(resource, 0x0) = 0x40000422;
    field<s32>(resource, 0x8) = 0x7010000;
    field<s32>(resource, 0x4) = 0x4E465443;
    field<s32>(resource, 0x10) = 0;
    field<s32>(resource, 0x14) = 0;
    if (!name) {
        nameBuffer = NULL;
    } else {
        u32 nameLength = strlen(name);
        if (nameLength < 0x100) copyLength = nameLength;
        if (nameLength >= 0x100) copyLength = 0x100;
        void* newName = (void*)vcall<s32>(allocator, 0x8, (s32)copyLength + 1, 4);
        memcpy(newName, (void*)name, copyLength);
        nameBuffer = newName;
        field<u8>(newName, copyLength) = 0;
    }
    if (nameBuffer) {
        field<s32>(resource, 0xC) = (s32)((u8*)nameBuffer + -resource - 0xC);
    } else {
        field<s32>(resource, 0xC) = 0;
    }
    field<s32>(resource, 0x20) = 0;
    field<s32>(resource, 0x24) = 0;
    field<s32>(resource, 0x28) = 0;
    field<s32>(resource, 0x2C) = 0;
    field<s32>(resource, 0x30) = 0x3F800000;
    field<s32>(resource, 0x34) = 0x3F800000;
    field<s32>(resource, 0x38) = 0x3F800000;
    field<s32>(resource, 0x3C) = 0;
    field<s32>(resource, 0x40) = 0;
    field<s32>(resource, 0x44) = 0;
    field<s32>(resource, 0x48) = 0;
    field<s32>(resource, 0x4C) = 0;
    field<s32>(resource, 0x50) = 0;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    copy<9>((void*)(resource + 0x84), (void*)&sIdentityMtx34);
    copy<3>((void*)(resource + 0xA8), (void*)data_00430C8C);
    field<s32>(resource, 0x18) |= 1;
    return (nw::gfx::ResAmbientLight*)resource;
}

void nw::gfx::AmbientLight::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup)
{
    s32 b30[1];
    s32 nodeDescriptionFlags[1];
    field<s32>(nodeDescriptionFlags, 0x0) = flags;
    s32 alignment = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x17C;
    nw::gfx::TransformNode::addInitializeMemorySize(calculator, resource, field<s32>(nodeDescriptionFlags, 0x0), maxCallbackNum, maxChildNum, maxAnimObjectNumPerGroup);
    s32 alignment2 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 0xD0;
    nw::os::MemorySizeCalculator* animGroupNum = (nw::os::MemorySizeCalculator*)field<u8>(nodeDescriptionFlags, 0x1);
    if (animGroupNum) {
        animGroupNum = (nw::os::MemorySizeCalculator*)resource->mAnimGroupNum;
        if ((s32)animGroupNum > 0) {
            nw::anim::ResAnimGroup* resAnimGroup = NULL;
            field<u8>(b30, 0x0) = (s32)resAnimGroup;
            s32 animGroupsOffset = resource->mAnimGroupsOffset;
            nw::anim::ResAnimGroup* animGroups = animGroupsOffset == 0 ? resAnimGroup : (nw::anim::ResAnimGroup*)((u8*)resource + animGroupsOffset + 0x2C);
            if (!animGroups) {
                resAnimGroup = NULL;
            } else {
                s32 animGroupOffset = field<s32>(animGroups, 0x28);
                if (animGroupOffset != 0) resAnimGroup = (nw::anim::ResAnimGroup*)((u8*)animGroups + animGroupOffset + 0x28);
            }
            field<u8>(b30, 0x0) = 1;
            s32 alignment3 = calculator->mAlignment;
            calculator->mSize = (s32)((s32)(calculator->mSize + alignment3) - 1 & ~(alignment3 - 1)) + 0x68;
            animGroupNum = calculator;
            nw::gfx::AnimGroup::addInitializeMemorySize(animGroupNum, resAnimGroup, field<s8>(b30, 0x0));
        }
    }
}

nw::gfx::AmbientLight* nw::gfx::AmbientLight::create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::SceneNode* childrenBegin2;
    nw::gfx::ResTransformNode* resTransformNode = resource;
    if (!resTransformNode || (0x40000422 & ~resTransformNode->mTypeInfo) != 0) resTransformNode = NULL;
    nw::gfx::ResTransformNode* resLight = resTransformNode;
    nw::gfx::TransformNode* light = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x17C, 4);
    if (light) {
        new (light) nw::gfx::TransformNode(allocator, resLight, description);
        field<s32>(light, 0x148) = 0;
        field<s32>(light, 0x0) = (s32)data_003D80A0;
        field<s32>(light, 0x170) = 0;
        field<s32>(light, 0x174) = 0;
        field<s32>(light, 0x178) = 0;
    }
    nw::gfx::TransformNode* result = light;
    ((void (*)(s32, s32))field<s32>(field<s32>(light, 0x0), 0x24))((s32)result, (s32)allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || (parent2 != result && !parent2->isDescendantOf(result))) && !result->mParent) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 isAdded = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    isAdded = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 v7 = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildrenBegin = v7;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 newChild = newChildrenBegin;
                        do {
                            s32 v12 = newChild;
                            if (v12 != 0) childrenBegin2 = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (v12 != 0) field<s32>(newChild, 0x0) = (s32)childrenBegin2;
                            newChild += 4;
                        } while (childrenBegin != childrenEnd);
                        childrenBegin = parent->mChildrenBegin;
                        childNum = (s32)((u8*)parent->mChildrenEnd + -(s32)childrenBegin) >> 2;
                    }
                    if (childrenBegin) {
                        nw::os::IAllocator* childrenAllocator2 = parent->mChildrenAllocator;
                        vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin);
                    }
                    parent->mChildrenBegin = (nw::gfx::SceneNode**)newChildrenBegin;
                    parent->mChildrenEnd = (nw::gfx::SceneNode**)(newChildrenBegin + (childNum << 2));
                    parent->mChildrenCapacity = parent->mChildrenCapacity & (s32)0xC0000000 | newCapacity;
                    isAdded = 1;
                } else {
                    isAdded = 0;
                }
                if (isAdded == 0) goto L7A;
            }
            childrenEnd2 = parent->mChildrenEnd;
            if (childrenEnd2) *childrenEnd2 = result;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        L7A:;
            if (isAdded != 0) result->mParent = parent->mChildrenOwner;
        }
    }
    return (nw::gfx::AmbientLight*)result;
}

nw::gfx::AmbientLight::~AmbientLight()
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

nw::ut::internal::RuntimeTypeInfo* nw::gfx::AmbientLight::getRuntimeTypeInfo()
{
    return &sAmbientLightTypeInfo;
}
