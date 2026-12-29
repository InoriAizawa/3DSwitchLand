#include "Library/Nw/TransformNode.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/Light.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

// The resource's rotation in radians becomes the local matrix; without a resource everything is an identity.
nw::gfx::TransformNode::TransformNode(nw::os::IAllocator* allocator, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description)
{
    f32 y;
    f32 z;
    mAllocator = allocator;
    mResource = resource;
    mChildrenAllocator = NULL;
    mChildrenBegin = NULL;
    mChildrenEnd = NULL;
    mChildrenCapacity = 0;
    mAnimBinding = NULL;
    mIsAnimBindingOwner = true;
    mIsVisible = true;
    field<s32>(this, 0x38) = 3;
    field<s32>(this, 0x34) = 0;
    mDescription = description;
    mParent = NULL;
    if (resource) mIsVisible = resource->mFlags & 1;
    nn::math::MTX34Copy(&mLocalTransform.mMtx, nn::math::MTX34Identity());
    mLocalTransform.mScale.x = 1.0f;
    mLocalTransform.mScale.y = 1.0f;
    mLocalTransform.mScale.z = 1.0f;
    mLocalTransform.mFlags = 0x801;
    nn::math::MTX34Copy(&mWorldTransform.mMtx, nn::math::MTX34Identity());
    mWorldTransform.mScale.x = 1.0f;
    mWorldTransform.mScale.y = 1.0f;
    mWorldTransform.mScale.z = 1.0f;
    mWorldTransform.mFlags = 0x801;
    nn::math::MTX34Copy(&mInverseWorldMatrix, nn::math::MTX34Identity());
    unk12C = 0;
    mCallbacks = NULL;
    unk134 = 1;
    mTransformNodeDescription = description;
    if (!resource) {
        nn::math::MTX34Copy(&mWorldMatrix, nn::math::MTX34Identity());
    } else {
        mLocalTransform.mScale = resource->mScale;
        f32 angleX = resource->mRotate.x * 40.743664f;
        f32 angleY = resource->mRotate.y * 40.743664f;
        f32 angleZ = resource->mRotate.z * 40.743664f;
        f32 absAngleX = __builtin_fabsf(angleX);
        s32 isNegativeX = !(angleX < 0.0f) ? 0 : 1;
        f32 absAngleY = __builtin_fabsf(angleY);
        s32 isNegativeY = !(angleY < 0.0f) ? 0 : 1;
        f32 absAngleZ = __builtin_fabsf(angleZ);
        s32 isNegativeZ = !(angleZ < 0.0f) ? 0 : 1;
        while (absAngleX >= 65536.0f) {
            absAngleX -= 65536.0f;
        }
        while (absAngleY >= 65536.0f) {
            absAngleY -= 65536.0f;
        }
        while (absAngleZ >= 65536.0f) {
            absAngleZ -= 65536.0f;
        }
        nw::math::SinCosSample* sampleX = &sNwSinCosTable[(u8)(u16)toUInt(absAngleX)];
        f32 fractionY = absAngleY - (f32)(u32)(u16)toUInt(absAngleY);
        f32 fractionX = absAngleX - (f32)(u32)(u16)toUInt(absAngleX);
        f32 fractionZ = absAngleZ - (f32)(u32)(u16)toUInt(absAngleZ);
        nw::math::SinCosSample* sampleY = &sNwSinCosTable[(u8)(u16)toUInt(absAngleY)];
        f32 sinX = sampleX->mSin + fractionX * sampleX->mSinDelta;
        f32 cosX = sampleX->mCos + fractionX * sampleX->mCosDelta;
        nw::math::SinCosSample* sampleZ = &sNwSinCosTable[(u8)(u16)toUInt(absAngleZ)];
        f32 cosY = sampleY->mCos + fractionY * sampleY->mCosDelta;
        f32 sinY = sampleY->mSin + fractionY * sampleY->mSinDelta;
        f32 cos = sampleZ->mCos;
        f32 cosDelta = sampleZ->mCosDelta;
        f32 sinZ = sampleZ->mSin + fractionZ * sampleZ->mSinDelta;
        if (isNegativeX != 0) sinX = -sinX;
        f32 cosZ = cos + fractionZ * cosDelta;
        if (isNegativeY != 0) sinY = -sinY;
        f32 x40 = sinX * cosY;
        if (isNegativeZ != 0) sinZ = -sinZ;
        mLocalTransform.mMtx.m[0][0] = cosZ * cosY;
        mLocalTransform.mMtx.m[1][0] = sinZ * cosY;
        mLocalTransform.mMtx.m[2][1] = x40;
        mLocalTransform.mMtx.m[2][2] = cosX * cosY;
        mLocalTransform.mMtx.m[0][1] = sinX * cosZ * sinY - cosX * sinZ;
        mLocalTransform.mMtx.m[1][2] = cosX * sinZ * sinY - sinX * cosZ;
        mLocalTransform.mMtx.m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
        mLocalTransform.mMtx.m[1][1] = cosX * cosZ + sinX * sinZ * sinY;
        mLocalTransform.mMtx.m[2][0] = -sinY;
        mLocalTransform.mMtx.m[0][3] = 0.0f;
        mLocalTransform.mMtx.m[1][3] = 0.0f;
        mLocalTransform.mMtx.m[2][3] = 0.0f;
        y = resource->mTranslate.y;
        z = resource->mTranslate.z;
        mLocalTransform.mMtx.m[0][3] = resource->mTranslate.x;
        mLocalTransform.mMtx.m[1][3] = y;
        mLocalTransform.mMtx.m[2][3] = z;
        mLocalTransform.mFlags |= 0x800;
        mWorldMatrix = resource->mWorldMtx;
    }
}

// The pointers to the original values are counted only if the group makes them.
void nw::gfx::AnimGroup::addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::anim::ResAnimGroup* resAnimGroup, bool isCreateOriginalValues)
{
    s32 alignment = calculator->mAlignment;
    s32 memberSize = resAnimGroup->mMemberNum << 2;
    s32 alignment2 = calculator->mAlignment;
    s32 alignment3 = calculator->mAlignment;
    s32 alignment4 = calculator->mAlignment;
    s32 size = ((s32)(((s32)(((s32)(((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + (resAnimGroup->mBlendOperationNum << 2) + alignment2) - 1 & ~(alignment2 - 1)) + memberSize + alignment3) - 1 & ~(alignment3 - 1)) + memberSize + alignment4) - 1 & ~(alignment4 - 1)) + memberSize;
    calculator->mSize = size;
    if (isCreateOriginalValues) {
        s32 alignment5 = calculator->mAlignment;
        calculator->mSize = memberSize + (size + alignment5 - 1 & ~(alignment5 - 1));
    }
}

void nw::gfx::TransformNode::addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup)
{
    s32 descriptionFlags[1];
    s32 b1c[1];
    s32 v4;
    s32 v2;
    field<u8>(b1c, 0x0) = flags;
    field<u8>(b1c, 0x1) = flags << 16 >> 0x18;
    field<s32>(descriptionFlags, 0x0) = field<s32>(b1c, 0x0);
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    calculator->mSize = ((s32)size + 0x1F & ~0x1F) + (maxChildNum << 2);
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 < (u32)alignment) maxAlignment2 = alignment;
    calculator->mMaxAlignment = maxAlignment2;
    if (maxCallbackNum != 0) {
        s32 alignment2 = calculator->mAlignment;
        s32 v = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 0x14;
        calculator->mSize = v;
        v2 = (v + calculator->mAlignment - 1 & ~(alignment2 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment3 = calculator->mAlignment;
        v2 = (s32)((s32)(calculator->mSize + alignment3) - 1 & ~(alignment3 - 1)) + 0x14;
    }
    calculator->mSize = v2;
    if (field<u8>(descriptionFlags, 0x1) != 0 && resource) {
        s32 animGroupNum = resource->mAnimGroupNum;
        if (animGroupNum != 0) {
            s32 alignment4 = calculator->mAlignment;
            s32 alignment5 = calculator->mAlignment;
            s32 alignment6 = calculator->mAlignment;
            calculator->mSize = ((s32)(((s32)(((s32)(calculator->mSize + alignment4) - 1 & ~(alignment4 - 1)) + alignment5) + 0x2B & ~(alignment5 - 1)) + (animGroupNum << 2) + alignment6) - 1 & ~(alignment6 - 1)) + (animGroupNum * maxAnimObjectNumPerGroup << 2);
        }
    }
    s32 alignment7 = calculator->mAlignment;
    s32 v3 = (s32)(calculator->mSize + alignment7) - 1 & ~(alignment7 - 1);
    if (maxCallbackNum == 0) {
        v4 = v3 + 0x14;
    } else {
        calculator->mSize = v3 + 0x14;
        s32 alignment8 = calculator->mAlignment;
        v4 = (v3 + alignment8 + 0x13 & ~(alignment8 - 1)) + (maxCallbackNum << 2);
    }
    calculator->mSize = v4;
}

s32 nw::gfx::Light::createAnimGroup(nw::os::IAllocator* allocator)
{
    s32 b1c[1];
    nw::gfx::Light* targetObject;
    s32 resAnimGroupAddress;
    nw::gfx::AnimGroup* newAnimGroup;
    s32 v = 0;
    s32 animResult = v;
    if (mAnimBinding) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 animGroupsOffset = resource->mAnimGroupsOffset;
        s32 animGroupTable = (s32)(animGroupsOffset == 0 ? (u8*)(void*)v : (u8*)resource + animGroupsOffset + 0x2C);
        if (animGroupTable == 0) {
            resAnimGroupAddress = 0;
        } else {
            s32 v5 = field<s32>(animGroupTable, 0x28);
            resAnimGroupAddress = v5 == 0 ? v : v5 + animGroupTable + 0x28;
        }
        s32 v6 = v;
        nw::anim::ResAnimGroup* resAnimGroup = (nw::anim::ResAnimGroup*)resAnimGroupAddress;
        field<u8>(b1c, 0x0) = 1;
        nw::gfx::AnimGroup* animGroup = (nw::gfx::AnimGroup*)vcall<s32>(allocator, 0x8, 0x68, 4);
        if (animGroup) {
            new (animGroup) nw::gfx::AnimGroup(resAnimGroup, this, allocator);
            newAnimGroup = animGroup;
            s32 initializeResult = animGroup->initialize(field<s8>(b1c, 0x0));
            if ((initializeResult >> 0x1F) + 1 != 0) goto L38;
            if (newAnimGroup) {
                vcall<void>(newAnimGroup, 0x0);
                nw::os::IAllocator* allocator2 = newAnimGroup->mAllocator;
                vcall<void>(allocator2, 0xC, (s32)newAnimGroup);
            }
        }
        newAnimGroup = (nw::gfx::AnimGroup*)v6;
    L38:;
        if (!newAnimGroup) animResult = (s32)(s32)0x80000000;
        v = animResult;
        if ((animResult & (s32)0x80000000) >= 0) {
            mAnimGroup = newAnimGroup;
            s32 memberNum = newAnimGroup->mResAnimGroup->mMemberNum;
            for (s32 i = 0; i < memberNum; i++) {
                nw::gfx::AnimGroup* animGroup3 = mAnimGroup;
                nw::anim::ResAnimGroup* resAnimGroup2 = animGroup3->mResAnimGroup;
                s32 membersOffset = resAnimGroup2->mMembersOffset;
                s32 memberTable = (s32)(membersOffset == 0 ? (u8*)(void*)v6 : (u8*)resAnimGroup2 + membersOffset + 0x14);
                s32 member = memberTable;
                if (memberTable != 0) {
                    s32 memberEntry = memberTable + (i << 4);
                    s32 memberOffset = field<s32>(memberEntry, 0x28);
                    member = memberOffset == 0 ? v6 : memberOffset + memberEntry + 0x28;
                }
                switch (field<s32>(member, 0x10) - 9) {
                case 0:
                    targetObject = this;
                    break;
                case 3:
                    targetObject = (nw::gfx::Light*)mResource;
                    if (!targetObject || (0x40000002 & ~field<s32>(targetObject, 0x0)) != 0) targetObject = (nw::gfx::Light*)v6;
                    break;
                case 4: case 5: case 6: case 7:
                    targetObject = (nw::gfx::Light*)mResource;
                    break;
                case 1: case 2: default:
                    targetObject = NULL;
                    break;
                }
                animGroup3->mTargetObjectsBegin[i] = targetObject;
                if (field<s32>(member, 0x10) != 9 || field<s32>(member, 0x14) != 0) {
                    mAnimGroup->mTargetsBegin[i] = (u8*)targetObject + field<s32>(member, 0x8);
                } else {
                    mAnimGroup->mTargetsBegin[i] = &mLocalTransform;
                }
                mAnimGroup->mTargetIndicesBegin[i] = v6;
                if (field<s32>(member, 0x10) != 9) {
                    mAnimGroup->mOriginalValues[i] = (u8*)mOriginalValue + field<s32>(member, 0x8);
                } else {
                    mAnimGroup->mOriginalValues[i] = &mOriginalTransform;
                }
            }
            *mAnimBinding->mAnimGroupsBegin = mAnimGroup;
        }
    }
    return v;
}

s32 nw::gfx::TransformNode::initialize(nw::os::IAllocator* allocator)
{
    s32 result = nw::gfx::SceneNode::initialize(allocator) | 0;
    s32 nodeResult = result;
    if ((result & (s32)0x80000000) >= 0) result = createCallbacks(allocator) | nodeResult;
    return result;
}

bool nw::gfx::SceneNode::isDescendantOf(nw::gfx::SceneNode* node)
{
    nw::gfx::SceneNode* parent = mParent;
    if (parent) {
        if (parent == node) return true;
        parent = (nw::gfx::SceneNode*)parent->isDescendantOf(node);
    }
    return (s32)parent;
}

s32 nw::gfx::TransformNode::createCallbacks(nw::os::IAllocator* allocator)
{
    s32 callbacks;
    s32 members;
    s32 capacity;
    s32 v = 0;
    s32 result = v;
    if (!mTransformNodeDescription.mIsFixedSizeMemory) {
        callbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (callbacks != 0) {
            field<s32>(callbacks, 0x0) = (s32)allocator;
            field<s32>(callbacks, 0x4) = (s32)allocator;
            field<s32>(callbacks, 0x8) = v;
            members = callbacks + 4;
            field<s32>(callbacks, 0xC) = v;
            capacity = 0x40000000;
            goto L47;
        }
    } else {
        s32 maxCallbackNum = mTransformNodeDescription.mMaxCallbackNum;
        if (maxCallbackNum != 0) {
            s32 fixedCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
            if (fixedCallbacks != 0) {
                s32 elements = vcall<s32>(allocator, 0x8, maxCallbackNum << 2, 4);
                if (elements == 0) {
                    vcall<void>(allocator, 0xC, fixedCallbacks);
                } else {
                    field<s32>(fixedCallbacks, 0x0) = (s32)allocator;
                    field<s32>(fixedCallbacks, 0x8) = elements;
                    field<s32>(fixedCallbacks, 0x4) = (s32)allocator;
                    field<s32>(fixedCallbacks, 0xC) = elements;
                    v = fixedCallbacks;
                    field<s32>(fixedCallbacks, 0x10) = (field<s32>(fixedCallbacks, 0x10) & (s32)0xC0000000 | maxCallbackNum) & 0x3FFFFFFF;
                }
            }
            callbacks = v;
            mCallbacks = (nw::ut::MoveArray*)v;
            goto L49;
        }
        callbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (callbacks != 0) {
            field<s32>(callbacks, 0x0) = (s32)allocator;
            field<s32>(callbacks, 0x4) = (s32)allocator;
            field<s32>(callbacks, 0x8) = v;
            members = callbacks + 4;
            field<s32>(callbacks, 0xC) = v;
            capacity = 0;
            goto L47;
        }
    }
    callbacks = v;
    goto L48;
L47:;
    field<s32>(members, 0xC) = capacity;
L48:;
    mCallbacks = (nw::ut::MoveArray*)callbacks;
L49:;
    if (callbacks == 0) result = (s32)(s32)0x80000000;
    return result;
}

nw::gfx::TransformNode* nw::gfx::TransformNode::create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::SceneNode* child;
    nw::gfx::TransformNode* transformNode = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x148, 4);
    if (transformNode) new (transformNode) nw::gfx::TransformNode(allocator, resource, description);
    nw::gfx::TransformNode* node = transformNode;
    ((void (*)(s32, s32))field<s32>(field<s32>(transformNode, 0x0), 0x24))((s32)node, (s32)allocator);
    if (parent) {
        nw::gfx::SceneNode* grandparent = parent->mParent;
        if ((!grandparent || (grandparent != node && !grandparent->isDescendantOf(node))) && !node->mParent) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 hasRoom = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    hasRoom = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 v7 = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildren = v7;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 v11 = newChildren;
                        do {
                            s32 v12 = v11;
                            if (v12 != 0) child = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (v12 != 0) field<s32>(v11, 0x0) = (s32)child;
                            v11 += 4;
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
                    hasRoom = 1;
                } else {
                    hasRoom = 0;
                }
                if (hasRoom == 0) goto L6D;
            }
            childrenEnd2 = parent->mChildrenEnd;
            if (childrenEnd2) *childrenEnd2 = node;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        L6D:;
            if (hasRoom != 0) node->mParent = parent->mChildrenOwner;
        }
    }
    return node;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::TransformNode::getRuntimeTypeInfo()
{
    return &sTransformNodeTypeInfo;
}
