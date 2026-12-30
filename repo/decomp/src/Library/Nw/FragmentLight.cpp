#include "Library/Nw/FragmentLight.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Light.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern u8 data_003D8118[];

void nw::gfx::destroyResFragmentLight(nw::os::IAllocator* allocator, nw::gfx::ResFragmentLight* resource)
{
    s32 distanceSamplerOffset = resource->mDistanceSamplerOffset;
    s32 originalOffset = distanceSamplerOffset;
    if (originalOffset != 0) distanceSamplerOffset = (s32)((u8*)resource + distanceSamplerOffset + 0x118);
    if (originalOffset == 0) distanceSamplerOffset = 0;
    vcall<void>(allocator, 0xC, distanceSamplerOffset);
    s32 angleSamplerOffset = resource->mAngleSamplerOffset;
    s32 angleSampler = (s32)(angleSamplerOffset == 0 ? NULL : (u8*)resource + angleSamplerOffset + 0x11C);
    s32 samplerTableOffset = field<s32>(angleSampler, 0x8);
    if (samplerTableOffset != 0) {
        s32 samplerTable = samplerTableOffset + angleSampler + 8;
        if (samplerTableOffset + angleSampler + 8 != 0) {
            if (samplerTableOffset == 0) samplerTable = 0;
            vcall<void>(allocator, 0xC, samplerTable);
        }
    }
    vcall<void>(allocator, 0xC, angleSampler);
    s32 nameOffset = resource->mNameOffset;
    if (nameOffset != 0) {
        s32 name = (s32)((u8*)resource + nameOffset + 0xC);
        if ((s32)((u8*)resource + nameOffset + 0xC) != 0) {
            if (nameOffset == 0) name = 0;
            vcall<void>(allocator, 0xC, name);
        }
    }
    vcall<void>(allocator, 0xC, (s32)resource);
}

void nw::gfx::Light::destroyOriginalValue()
{
    nw::os::IAllocator* allocator = mAllocator;
    vcall<void>(allocator, 0xC, (s32)mOriginalValue);
    mOriginalValue = NULL;
}

s32 nw::gfx::FragmentLight::initialize(nw::os::IAllocator* allocator)
{
    s32 result = nw::gfx::TransformNode::initialize(allocator) | 0;
    s32 nodeResult = result;
    if ((result & (s32)0x80000000) >= 0) {
        result = createOriginalValue(allocator) | nodeResult;
        s32 originalValueResult = result;
        if ((result & (s32)0x80000000) >= 0) result = createAnimGroup(allocator) | originalValueResult;
    }
    return result;
}

// Makes a light without a graphics file; its resource is made here, too.
nw::gfx::FragmentLight* nw::gfx::FragmentLight::createDynamic(const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::os::IAllocator* resLightAllocator;
    s32 unownedResLight;
    nw::gfx::ResFragmentLight* resLight = nw::gfx::createResFragmentLight(allocator, NULL);
    nw::gfx::TransformNode* light = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x188, 4);
    s32 isCreated = 0;
    s32 zero_ = isCreated;
    if (light) {
        isCreated = 1;
        nw::gfx::ResFragmentLight* ownedResLight = resLight;
        resLight = (nw::gfx::ResFragmentLight*)zero_;
        resLightAllocator = allocator;
        new (light) nw::gfx::TransformNode(allocator, (nw::gfx::ResTransformNode*)ownedResLight, description);
        field<s32>(light, 0x148) = zero_;
        field<s32>(light, 0x0) = (s32)data_003D8118;
        field<s32>(light, 0x170) = zero_;
        field<s32>(light, 0x174) = (s32)ownedResLight;
        field<s32>(light, 0x178) = (s32)resLightAllocator;
        unownedResLight = zero_;
        copy<3>((u8*)light + 0x17C, (u8*)light->mResource + 0x10C);
    }
    nw::gfx::TransformNode* result = light;
    if (isCreated != 0) {
        nw::gfx::ResFragmentLight* leftResLight = (nw::gfx::ResFragmentLight*)unownedResLight;
        if (leftResLight) nw::gfx::destroyResFragmentLight(resLightAllocator, leftResLight);
    }
    result->initialize(allocator);
    nw::gfx::ResFragmentLight* leftResLight2 = resLight;
    if (leftResLight2) nw::gfx::destroyResFragmentLight(allocator, leftResLight2);
    return (nw::gfx::FragmentLight*)result;
}

// Keeps a copy of the resource, which an animation blends with and falls back to.
s32 nw::gfx::FragmentLight::createOriginalValue(nw::os::IAllocator* allocator)
{
    s32 newValue;
    s32 newMemory = vcall<s32>(allocator, 0x8, 0x134, 4);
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
        field<s32>(newValue, 0xB8) = field<s32>(resource, 0xB8);
        copy<4>((void*)(newValue + 0xBC), (u8*)resource + 0xBC);
        copy<4>((void*)(newValue + 0xCC), (u8*)resource + 0xCC);
        copy<4>((void*)(newValue + 0xDC), (u8*)resource + 0xDC);
        copy<4>((void*)(newValue + 0xEC), (u8*)resource + 0xEC);
        field<s32>(newValue, 0xFC) = field<s32>(resource, 0xFC);
        field<s32>(newValue, 0x100) = field<s32>(resource, 0x100);
        field<s32>(newValue, 0x104) = field<s32>(resource, 0x104);
        field<s32>(newValue, 0x108) = field<s32>(resource, 0x108);
        copy<3>((void*)(newValue + 0x10C), (u8*)resource + 0x10C);
        field<s32>(newValue, 0x118) = field<s32>(resource, 0x118);
        field<s32>(newValue, 0x11C) = field<s32>(resource, 0x11C);
        field<f32>(newValue, 0x120) = field<f32>(resource, 0x120);
        field<f32>(newValue, 0x124) = field<f32>(resource, 0x124);
        field<s32>(newValue, 0x128) = field<s32>(resource, 0x128);
        field<s32>(newValue, 0x12C) = field<s32>(resource, 0x12C);
        field<u8>(newValue, 0x130) = field<u8>(resource, 0x130);
        field<u8>(newValue, 0x131) = field<u8>(resource, 0x131);
        field<u8>(newValue, 0x132) = field<u8>(resource, 0x132);
        field<u8>(newValue, 0x133) = field<u8>(resource, 0x133);
    }
    mOriginalValue = (void*)newValue;
    copy<9>(&mOriginalTransform, &mResource->mScale);
    return 0;
}

// The parameters after the resource are a SceneNodeDescription passed by value.
void nw::gfx::FragmentLight::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, u32 nodeFlags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup)
{
    s32 b30[1];
    s32 nodeDescriptionFlags[1];
    field<s32>(nodeDescriptionFlags, 0x0) = nodeFlags;
    s32 alignment = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x188;
    nw::gfx::TransformNode::addInitializeMemorySize(calculator, resource, field<s32>(nodeDescriptionFlags, 0x0), maxCallbackNum, maxChildNum, maxAnimObjectNumPerGroup);
    s32 alignment2 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 0x134;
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

nw::gfx::ResFragmentLight* nw::gfx::createResFragmentLight(nw::os::IAllocator* allocator, const char* name)
{
    u32 copyLength;
    s32 m;
    void* nameBuffer;
    s32 clearPos = vcall<s32>(allocator, 0x8, 0x134, 4);
    s32 resource = clearPos;
    s32 i = 0x134;
    do {
        i--;
        field<u8>(clearPos, 0x0) = 0;
        clearPos++;
    } while (i != 0);
    field<s32>(resource, 0x0) = 0x400000A2;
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
    copy<8>((void*)(resource + 0x84), (void*)&sIdentityMtx34);
    copy<4>((void*)(resource + 0xA4), (void*)data_00430C88);
    field<s32>(resource, 0x18) |= 1;
    s32 distanceClearPos = vcall<s32>(allocator, 0x8, 16, 4);
    s32 distanceSampler = distanceClearPos;
    s32 j = 16;
    do {
        j--;
        field<u8>(distanceClearPos, 0x0) = 0;
        distanceClearPos++;
    } while (j != 0);
    field<s32>(distanceSampler, 0xC) = 0;
    field<s32>(distanceSampler, 0x0) = 0x40000000;
    field<s32>(distanceSampler, 0x4) = 0;
    s32 angleClearPos = vcall<s32>(allocator, 0x8, 0xC, 4);
    s32 angleSampler = angleClearPos;
    s32 k = 0xC;
    do {
        k--;
        field<u8>(angleClearPos, 0x0) = 0;
        angleClearPos++;
    } while (k != 0);
    s32 tableClearPos = vcall<s32>(allocator, 0x8, 16, 4);
    s32 angleTable = tableClearPos;
    m = 16;
    do {
        m--;
        field<u8>(tableClearPos, 0x0) = 0;
        tableClearPos++;
    } while (m != 0);
    field<s32>(angleTable, 0x4) = 0;
    field<s32>(angleTable, 0x0) = 0x40000000;
    field<s32>(angleTable, 0xC) = 0;
    if (angleTable != 0) {
        field<s32>(angleSampler, 0x8) = angleTable - (angleSampler + 8);
    } else {
        field<s32>(angleSampler, 0x8) = 0;
    }
    field<s32>(angleSampler, 0x0) = 0;
    field<s32>(angleSampler, 0x4) = 0;
    if (distanceSampler != 0) {
        field<s32>(resource, 0x118) = distanceSampler - (resource + 0x118);
    } else {
        field<s32>(resource, 0x118) = 0;
    }
    if (angleSampler != 0) {
        field<s32>(resource, 0x11C) = angleSampler - (resource + 0x11C);
    } else {
        field<s32>(resource, 0x11C) = 0;
    }
    return (nw::gfx::ResFragmentLight*)resource;
}

nw::gfx::FragmentLight* nw::gfx::FragmentLight::create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::ResTransformNode* resTransformNode = resource;
    if (!resTransformNode || (0x400000A2 & ~resource->mTypeInfo) != 0) resource = NULL;
    nw::gfx::ResTransformNode* resLight = resource;
    nw::gfx::TransformNode* light = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x188, 4);
    if (light) {
        new (light) nw::gfx::TransformNode(allocator, resLight, description);
        field<s32>(light, 0x148) = 0;
        field<s32>(light, 0x0) = (s32)data_003D8118;
        field<s32>(light, 0x170) = 0;
        field<s32>(light, 0x174) = 0;
        field<s32>(light, 0x178) = 0;
        copy<3>((u8*)light + 0x17C, (u8*)resLight + 0x10C);
    }
    nw::gfx::TransformNode* result = light;
    ((void (*)(s32, s32))field<s32>(field<s32>(light, 0x0), 0x24))((s32)result, (s32)allocator);
    if (parent) parent->attachChild(result);
    return (nw::gfx::FragmentLight*)result;
}

nw::gfx::FragmentLight::~FragmentLight()
{
    destroyOriginalValue();
    nw::gfx::ResTransformNode* dynamicResource = mDynamicResource;
    if (dynamicResource) nw::gfx::destroyResFragmentLight(mDynamicResourceAllocator, (nw::gfx::ResFragmentLight*)dynamicResource);
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::FragmentLight::getRuntimeTypeInfo()
{
    return &sFragmentLightTypeInfo;
}
