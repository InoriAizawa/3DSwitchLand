#include "Library/Nw/CalculatedTransform.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/BasicSkeleton.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/MatrixPose.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/ResSkeletalModel.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/SkeletalModelDescription.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/SkeletonUpdaterUpdate.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D81BC[];

s32 nw::gfx::SkeletalModel::initialize(nw::os::IAllocator* allocator)
{
    s32 result = nw::gfx::Model::initialize(allocator) | 0;
    s32 modelResult = result;
    if ((result & (s32)0x80000000) >= 0) {
        if (!mIsSkeletonShared) {
            modelResult |= createSkeletalAnimGroup(allocator);
            result = modelResult;
            if ((modelResult & (s32)0x80000000) < 0) return result;
        }
        result = modelResult;
    }
    return result;
}

s32 nw::gfx::SkeletalModel::createSkeletalAnimGroup(nw::os::IAllocator* allocator)
{
    s32 b48[4];
    nw::ut::ResDictionary* b38[5];
    s32 member;
    s32 bone;
    s32 originalBone;
    nw::gfx::CalculatedTransform* targetTransform;
    s32 targetBone;
    s32 memberIndex;
    s32 groupResource;
    s32 groupType;
    nw::gfx::AnimGroup* newAnimGroup;
    b38[3] = NULL;
    nw::gfx::AnimBinding* animBinding = mAnimBinding;
    s32 result = 0;
    b38[2] = (nw::ut::ResDictionary*)animBinding;
    if (animBinding) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 skeletonOffset = field<s32>(resource, 0xE0);
        b38[4] = skeletonOffset == 0 ? NULL : (nw::ut::ResDictionary*)((u8*)resource + skeletonOffset + 0xE0);
        nw::gfx::Skeleton* skeleton = mSkeleton;
        skeleton->getLocalTransformPose();
        nw::gfx::Skeleton* skeleton2 = mSkeleton;
        b38[1] = (nw::ut::ResDictionary*)skeleton2->getOriginalPose();
        s32 animGroupNum = resource->mAnimGroupNum;
        s32 animGroupIndex = 0;
        if (animGroupNum > 0) {
            s32 animGroupsOffset = resource->mAnimGroupsOffset;
            for (;;) {
                s32 animGroupDictionary = (s32)(animGroupsOffset == 0 ? NULL : (u8*)resource + animGroupsOffset + 0x2C);
                groupResource = animGroupDictionary;
                if (animGroupDictionary == 0) {
                    groupType = field<s32>(groupResource, 0xC);
                    if ((field<s32>(groupResource, 0x4) & 1) == 0) goto LE3;
                } else {
                    s32 animGroupNode = animGroupDictionary + (animGroupIndex << 4);
                    s32 animGroupOffset = field<s32>(animGroupNode, 0x28);
                    if (animGroupOffset == 0) {
                        groupResource = 0;
                        groupType = field<s32>(groupResource, 0xC);
                        if ((field<s32>(groupResource, 0x4) & 1) == 0) goto LE3;
                    } else {
                        groupResource = animGroupNode + animGroupOffset + 0x28;
                        groupType = field<s32>(groupResource, 0xC);
                        if ((field<s32>(groupResource, 0x4) & 1) == 0) goto LE3;
                    }
                }
                if (groupType == 1) break;
            LE3:;
                animGroupIndex++;
                if (animGroupIndex >= animGroupNum) goto LE6;
            }
            field<s32>(b48, 0x8) = groupResource;
            field<s32>(b48, 0x4) = (s32)this;
            field<u8>(b48, 0xC) = 1;
            nw::gfx::AnimGroup* animGroup = (nw::gfx::AnimGroup*)vcall<s32>(allocator, 0x8, 0x68, 4);
            if (animGroup) {
                new (animGroup) nw::gfx::AnimGroup((nw::anim::ResAnimGroup*)field<s32>(b48, 0x8), (nw::gfx::TransformNode*)field<s32>(b48, 0x4), allocator);
                newAnimGroup = animGroup;
                s32 initializeResult = animGroup->initialize(true);
                if ((initializeResult >> 0x1F) + 1 != 0) goto L54;
                if (newAnimGroup) {
                    vcall<void>(newAnimGroup, 0x0);
                    nw::os::IAllocator* allocator2 = newAnimGroup->mAllocator;
                    vcall<void>(allocator2, 0xC, (s32)newAnimGroup);
                }
            }
            newAnimGroup = NULL;
        L54:;
            result = (s32)b38[3];
            if (!newAnimGroup) {
                result |= (s32)0x80000000;
                b38[3] = (nw::ut::ResDictionary*)result;
            }
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            s32 memberNum = newAnimGroup->mResAnimGroup->mMemberNum;
            for (memberIndex = 0; memberIndex < memberNum; memberIndex++) {
                nw::anim::ResAnimGroup* resAnimGroup = newAnimGroup->mResAnimGroup;
                s32 membersOffset = resAnimGroup->mMembersOffset;
                s32 memberDictionary = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
                if (memberDictionary == 0) {
                    member = 0;
                } else {
                    s32 memberNode = memberDictionary + (memberIndex << 4);
                    s32 memberOffset = field<s32>(memberNode, 0x28);
                    member = memberOffset == 0 ? 0 : memberOffset + memberNode + 0x28;
                }
                s32 nameOffset = field<s32>(member, 0x4);
                const char* boneName = nameOffset != 0 ? (const char*)(nameOffset + member + 4) : (const char*)nameOffset;
                s32 resSkeleton = (s32)b38[4];
                s32 bonesOffset = field<s32>(resSkeleton, 0x1C);
                s32 boneDictionary = bonesOffset == 0 ? 0 : resSkeleton + bonesOffset + 0x1C;
                const char* searchedName = (const char*)boneDictionary;
                s32 v24 = 0;
                if ((u32)(s32)searchedName != (u32)v24) {
                    searchedName = boneName;
                    v24 = 0;
                }
                b38[0] = (nw::ut::ResDictionary*)boneDictionary;
                if ((u32)(s32)searchedName != (u32)v24) {
                    nw::ut::ResDictionaryNode* boneNode = nw::ut::findDictionaryNode((nw::ut::ResDictionary**)b38, boneName, strlen(boneName));
                    if (boneNode) {
                        s32 boneOffset = field<s32>(boneNode, 0xC);
                        bone = (s32)(boneOffset == 0 ? NULL : (u8*)boneNode + boneOffset + 0xC);
                        goto L89;
                    }
                }
                bone = 0;
            L89:;
                s32 boneIndex = field<s32>(bone, 0x8);
                newAnimGroup->mTargetIndicesBegin[memberIndex] = boneIndex;
                s32 originalSkeleton = field<s32>(b38[1], 0x0);
                s32 originalBonesOffset = field<s32>(originalSkeleton, 0x1C);
                s32 originalBoneDictionary = originalBonesOffset == 0 ? 0 : originalSkeleton + originalBonesOffset + 0x1C;
                if (originalBoneDictionary == 0) {
                    originalBone = 0;
                } else {
                    s32 originalBoneNode = originalBoneDictionary + (boneIndex << 4);
                    s32 originalBoneOffset = field<s32>(originalBoneNode, 0x28);
                    originalBone = originalBoneOffset == 0 ? 0 : originalBoneNode + originalBoneOffset + 0x28;
                }
                newAnimGroup->mOriginalValues[memberIndex] = (void*)(originalBone + 32);
                if (field<s32>(member, 0x10) != 0) {
                    targetTransform = NULL;
                } else {
                    s32 targetNameOffset = field<s32>(member, 0x1C);
                    nw::gfx::ResTransformNode* resource2 = mResource;
                    const char* targetBoneName = targetNameOffset == 0 ? NULL : (const char*)(targetNameOffset + member + 0x1C);
                    if (!resource2 || (0x40000092 & ~resource2->mTypeInfo) != 0) resource2 = NULL;
                    s32 targetSkeletonOffset = field<s32>(resource2, 0xE0);
                    s32 targetSkeleton = (s32)(targetSkeletonOffset == 0 ? NULL : (u8*)resource2 + targetSkeletonOffset + 0xE0);
                    s32 targetBonesOffset = field<s32>(targetSkeleton, 0x1C);
                    s32 targetBoneDictionary = targetBonesOffset == 0 ? 0 : targetSkeleton + targetBonesOffset + 0x1C;
                    const char* searchedTargetName = (const char*)targetBoneDictionary;
                    s32 v41 = 0;
                    if ((u32)(s32)searchedTargetName != (u32)v41) {
                        searchedTargetName = targetBoneName;
                        v41 = 0;
                    }
                    field<s32>(b48, 0x0) = targetBoneDictionary;
                    if ((u32)(s32)searchedTargetName != (u32)v41) {
                        nw::ut::ResDictionaryNode* targetBoneNode = nw::ut::findDictionaryNode((nw::ut::ResDictionary**)b48, targetBoneName, strlen(targetBoneName));
                        if (targetBoneNode) {
                            s32 targetBoneOffset = field<s32>(targetBoneNode, 0xC);
                            targetBone = (s32)(targetBoneOffset == 0 ? NULL : (u8*)targetBoneNode + targetBoneOffset + 0xC);
                            goto LCA;
                        }
                    }
                    targetBone = 0;
                LCA:;
                    s32 targetBoneIndex = field<s32>(targetBone, 0x8);
                    nw::gfx::Skeleton* skeleton3 = mSkeleton;
                    nw::gfx::TransformPose* localTransformPose_ = skeleton3->getLocalTransformPose();
                    targetTransform = &localTransformPose_->mBegin[targetBoneIndex];
                }
                newAnimGroup->mTargetObjectsBegin[memberIndex] = targetTransform;
            }
            field<s32>(b38[2]->unkC.mRefBit, animGroupIndex * 4) = (s32)newAnimGroup;
            mSkeletalAnimGroup = newAnimGroup;
            mSkeletalAnimGroupIndex = animGroupIndex;
            bindSkeletalAnimTargets(newAnimGroup, mIsAnimTargetWorldMatrix);
        }
    LE6:;
        result = (s32)b38[3];
    }
    return result;
}

nw::gfx::SkeletalModel* nw::gfx::SkeletalModel::create(const nw::gfx::SkeletalModelDescription& description, nw::gfx::TransformNode* parent, nw::gfx::ResSkeletalModel* resource, nw::os::IAllocator* allocator)
{
    s32 newSkeleton[5];
    nw::gfx::TransformPose transformPose;
    s32 heldSkeleton[2];
    nw::gfx::CalculatedTransform* freedSkeleton;
    nw::os::IAllocator* freeingAllocator;
    s32 freeFunc;
    nw::gfx::TransformNode* model;
    nw::gfx::SceneNode* child;
    nw::gfx::SceneNode** childSlot;
    s32 isEnd;
    s32 isShared = 1;
    field<s32>(heldSkeleton, 0x0) = 0;
    field<u8>(heldSkeleton, 0x4) = 1;
    nw::gfx::Skeleton* sharedSkeleton = description.mSharedSkeleton;
    if (!sharedSkeleton) {
        s32 skeletonOffset = resource->mSkeletonOffset;
        s32 resSkeleton = (s32)(skeletonOffset == 0 ? NULL : (u8*)resource + skeletonOffset + 0xE0);
        field<s32>(newSkeleton, 0x10) = resSkeleton;
        s32 boneNum = field<s32>(resSkeleton, 0x18);
        if (boneNum == 0) {
            field<s32>(newSkeleton, 0x8) = 0;
        } else {
            field<s32>(newSkeleton, 0x8) = vcall<s32>(allocator, 0x8, boneNum << 6, 32);
        }
        s32 ownResSkeleton = field<s32>(newSkeleton, 0x10);
        field<s32>(newSkeleton, 0xC) = (0 & (s32)0xC0000000 | boneNum) & 0x3FFFFFFF;
        s32 bonesOffset = field<s32>(ownResSkeleton, 0x1C);
        s32 transformsEnd = field<s32>(newSkeleton, 0x8);
        s32 boneDictionary = bonesOffset == 0 ? 0 : ownResSkeleton + bonesOffset + 0x1C;
        s32 boneNode = boneDictionary != 0 ? boneDictionary + 0x1C : boneDictionary;
        s32 boneNodesEnd = boneNode + (field<s32>(ownResSkeleton, 0x18) << 4);
        s32 isEmpty = boneNode != boneNodesEnd ? 0 : 1;
        if ((isEmpty ^ 1) != 0) {
            do {
                s32 boneOffset = field<s32>(boneNode, 0xC);
                nw::gfx::ResBone* resBone = boneOffset == 0 ? NULL : (nw::gfx::ResBone*)(boneOffset + boneNode + 0xC);
                nw::gfx::CalculatedTransform* boneTransform = (nw::gfx::CalculatedTransform*)transformsEnd;
                transformsEnd += 64;
                if (boneTransform) {
                    boneTransform->mFlags = 0x801;
                    nw::gfx::setTransformFromBone(boneTransform, resBone);
                }
                boneNode += 16;
                isEnd = boneNode != boneNodesEnd ? 0 : 1;
            } while ((isEnd ^ 1) != 0);
        }
        s32 transformsBegin = field<s32>(newSkeleton, 0x8);
        transformPose.mEnd = (nw::gfx::CalculatedTransform*)transformsEnd;
        transformPose.mBegin = (nw::gfx::CalculatedTransform*)transformsBegin;
        s32 transformCapacity = field<s32>(newSkeleton, 0xC);
        transformPose.mAllocator = allocator;
        transformPose.mCapacity = transformCapacity;
        field<s32>(newSkeleton, 0x0) = (s32)nw::gfx::BasicSkeleton::create((nw::gfx::ResSkeleton*)field<s32>(newSkeleton, 0x10), description.mMaxCallbackNum, description.mIsFixedSizeMemory, &transformPose, allocator);
        field<u8>(newSkeleton, 0x4) = 1;
        if ((s32)heldSkeleton != (s32)newSkeleton) {
            s32 isNewOwned = field<s32>(newSkeleton, 0x4);
            s32 previousSkeleton = field<s32>(heldSkeleton, 0x0);
            field<s32>(heldSkeleton, 0x0) = field<s32>(newSkeleton, 0x0);
            field<s32>(newSkeleton, 0x0) = previousSkeleton;
            u8 isPreviousOwned = field<u8>(heldSkeleton, 0x4);
            field<u8>(heldSkeleton, 0x4) = isNewOwned;
            field<u8>(newSkeleton, 0x4) = isPreviousOwned;
        }
        s32 droppedSkeleton = field<s32>(newSkeleton, 0x0);
        if (droppedSkeleton != 0 && field<u8>(newSkeleton, 0x4) != 0) {
            vcall<void>(droppedSkeleton, 0x0);
            s32 skeletonAllocator = field<s32>(droppedSkeleton, 0x4);
            vcall<void>(skeletonAllocator, 0xC, droppedSkeleton);
        }
        nw::gfx::CalculatedTransform* begin = transformPose.mBegin;
        s32 transformsSize = (s32)((u8*)transformPose.mEnd + -(s32)begin);
        for (s32 i = 1; (transformsSize >> 6) + 1 > i; i++) {
        }
        nw::os::IAllocator* allocator2 = transformPose.mAllocator;
        transformPose.mEnd = begin;
        if (allocator2) {
            nw::gfx::CalculatedTransform* begin2 = transformPose.mBegin;
            if (begin2) {
                nw::os::IAllocator* allocator3 = transformPose.mAllocator;
                vcall<void>(allocator3, 0xC, (s32)begin2);
            }
        }
        isShared = 0;
        for (s32 j = 1; (0 >> 6) + 1 > j; j++) {
        }
        if (true) goto LB2;
        freedSkeleton = NULL;
        freeingAllocator = allocator;
        freeFunc = field<s32>(field<s32>(allocator, 0x0), 0xC);
    } else {
        transformPose.mEnd = (nw::gfx::CalculatedTransform*)sharedSkeleton;
        field<u8>(&transformPose, 0xC) = 0;
        if ((u32)(s32)heldSkeleton != (u32)(s32)&transformPose.mEnd) {
            nw::gfx::CalculatedTransform* end = transformPose.mEnd;
            u32 capacity = transformPose.mCapacity;
            s32 replacedSkeleton = field<s32>(heldSkeleton, 0x0);
            field<u8>(&transformPose, 0xC) = 1;
            field<s32>(heldSkeleton, 0x0) = (s32)end;
            transformPose.mEnd = (nw::gfx::CalculatedTransform*)replacedSkeleton;
            field<u8>(heldSkeleton, 0x4) = capacity;
        }
        nw::gfx::CalculatedTransform* end2 = transformPose.mEnd;
        if (!end2 || field<u8>(&transformPose, 0xC) == 0) goto LB2;
        vcall<void>(end2, 0x0);
        freeingAllocator = (nw::os::IAllocator*)bits(end2->mMtx.m[0][1]);
        freeFunc = field<s32>(field<s32>(freeingAllocator, 0x0), 0xC);
        freedSkeleton = end2;
    }
    ((void (*)(s32, s32))freeFunc)((s32)freeingAllocator, (s32)freedSkeleton);
LB2:;
    nw::gfx::TransformNode* memory = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x234, 4);
    if (!memory) {
        model = NULL;
    } else {
        new (memory) nw::gfx::TransformNode(allocator, (nw::gfx::ResTransformNode*)resource, description);
        model = memory;
        field<s32>(memory, 0x0) = (s32)data_003D862C;
        field<s32>(memory, 0x148) = 0;
        field<s32>(memory, 0x14C) = 0;
        field<s32>(memory, 0x150) = 0;
        field<s32>(memory, 0x154) = 0;
        field<s32>(memory, 0x158) = 0;
        field<s32>(memory, 0x15C) = 0;
        field<s32>(memory, 0x160) = 0;
        field<s32>(memory, 0x164) = 0;
        field<s32>(memory, 0x168) = 0;
        field<s32>(memory, 0x16C) = 0;
        field<s32>(memory, 0x170) = 0;
        field<s32>(memory, 0x174) = 0;
        field<s32>(model, 0x178) = 0;
        field<s32>(model, 0x17C) = 0;
        field<s32>(model, 0x180) = 0;
        field<s32>(model, 0x184) = 0;
        field<s32>(model, 0x188) = description.mBufferOption;
        transformPose.mCapacity = (s32)((u8*)model + 0x18C);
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
        nn::math::MTX34Copy((sead::Matrix34f*)transformPose.mCapacity, &sIdentityMtx34);
        transformPose.mCapacity = (s32)((u8*)model + 0x1BC);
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
        nn::math::MTX34Copy((sead::Matrix34f*)transformPose.mCapacity, &sIdentityMtx34);
        field<s32>(model, 0x1EC) = 0;
        field<u8>(model, 0x1F0) = 1;
        field<u8>(model, 0x1F4) = 0;
        field<u8>(model, 0x1F5) = 1;
        field<u8>(model, 0x1F6) = 1;
        s32 sharedMaterialModel = (s32)description.mSharedMaterialModel;
        s32 sharedMeshNodeVisibilityModel = (s32)description.mSharedMeshNodeVisibilityModel;
        if (sharedMaterialModel != 0) sharedMaterialModel = 1;
        if (sharedMeshNodeVisibilityModel != 0) sharedMeshNodeVisibilityModel = 2;
        field<u8>(model, 0x1F7) = sharedMaterialModel | sharedMeshNodeVisibilityModel;
        field<s32>(model, 0x1F8) = 0;
        field<s32>(model, 0x1FC) = 0;
        field<s32>(model, 0x200) = 0;
        field<s32>(model, 0x204) = 0;
        field<s32>(model, 0x208) = 0;
        field<s32>(model, 0x20C) = 0;
        field<s32>(model, 0x210) = 0;
        field<s32>(model, 0x214) = 0;
        field<s32>(model, 0x218) = (s32)&description;
        field<s32>(model, 0x21C) = 0;
        bool isVisible = resource->mIsVisible;
        if (isVisible) isVisible = true;
        field<u8>(model, 0x1F6) = isVisible;
        field<s32>(model, 0x0) = (s32)data_003D81BC;
        field<s32>(model, 0x220) = field<s32>(heldSkeleton, 0x0);
        field<u8>(model, 0x224) = field<u8>(heldSkeleton, 0x4);
        field<s32>(heldSkeleton, 0x0) = 0;
        field<s32>(model, 0x22C) = -1;
        field<s32>(model, 0x228) = 0;
        field<u8>(model, 0x230) = isShared;
        field<u8>(model, 0x231) = 0;
        if (isShared == 0) field<s32>(field<s32>(model, 0x220), 0xC) = (s32)model;
    }
    model->initialize(allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || (parent2 != model && !parent2->isDescendantOf(model))) && !model->mParent) {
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
                if (isAttached == 0) goto L1B4;
            }
            childSlot = parent->mChildrenEnd;
            if (childSlot) *childSlot = model;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        L1B4:;
            if (isAttached != 0) model->mParent = parent->mChildrenOwner;
        }
    }
    s32 remainingSkeleton = field<s32>(heldSkeleton, 0x0);
    if (remainingSkeleton != 0 && field<u8>(heldSkeleton, 0x4) != 0) {
        vcall<void>(remainingSkeleton, 0x0);
        s32 remainingAllocator = field<s32>(remainingSkeleton, 0x4);
        vcall<void>(remainingAllocator, 0xC, remainingSkeleton);
    }
    return (nw::gfx::SkeletalModel*)model;
}

nw::gfx::SkeletalModel::~SkeletalModel()
{
    nw::gfx::AnimGroup* skeletalAnimGroup = mSkeletalAnimGroup;
    if (skeletalAnimGroup) {
        vcall<void>(skeletalAnimGroup, 0x0);
        nw::os::IAllocator* allocator = skeletalAnimGroup->mAllocator;
        vcall<void>(allocator, 0xC, (s32)skeletalAnimGroup);
        mSkeletalAnimGroup = NULL;
    }
    nw::gfx::Skeleton* skeleton = mSkeleton;
    nw::gfx::Skeleton* ownedSkeleton = skeleton;
    s32 v5 = 0;
    if ((u32)(s32)ownedSkeleton != (u32)v5) {
        ownedSkeleton = (nw::gfx::Skeleton*)mIsSkeletonOwner;
        v5 = 0;
        if ((u32)(s32)ownedSkeleton != (u32)v5) {
            vcall<void>(skeleton, 0x0);
            nw::os::IAllocator* allocator2 = skeleton->mAllocator;
            vcall<void>(allocator2, 0xC, (s32)skeleton);
        }
    }
}

void nw::gfx::setTransformFromBone(nw::gfx::CalculatedTransform* transform, nw::gfx::ResBone* bone)
{
    s32 isNoTranslate = 0;
    s32 isNoRotate = isNoTranslate;
    transform->mScale = bone->mScale;
    f32 indexX = bone->mRotate.x * 40.743664f;
    f32 indexY = bone->mRotate.y * 40.743664f;
    f32 indexZ = bone->mRotate.z * 40.743664f;
    f32 positiveIndexX = __builtin_fabsf(indexX);
    s32 isNegativeX = !(indexX < 0.0f) ? 0 : 1;
    f32 positiveIndexY = __builtin_fabsf(indexY);
    s32 isNegativeY = !(indexY < 0.0f) ? 0 : 1;
    f32 positiveIndexZ = __builtin_fabsf(indexZ);
    while (positiveIndexX >= 65536.0f) {
        positiveIndexX -= 65536.0f;
    }
    while (positiveIndexY >= 65536.0f) {
        positiveIndexY -= 65536.0f;
    }
    while (positiveIndexZ >= 65536.0f) {
        positiveIndexZ -= 65536.0f;
    }
    nw::math::SinCosSample* sampleX = &sNwSinCosTable[(u8)(u16)toUInt(positiveIndexX)];
    f32 fractionX = positiveIndexX - (f32)(u32)(u16)toUInt(positiveIndexX);
    f32 fractionY = positiveIndexY - (f32)(u32)(u16)toUInt(positiveIndexY);
    f32 cosX = sampleX->mCos + fractionX * sampleX->mCosDelta;
    f32 fractionZ = positiveIndexZ - (f32)(u32)(u16)toUInt(positiveIndexZ);
    nw::math::SinCosSample* sampleY = &sNwSinCosTable[(u8)(u16)toUInt(positiveIndexY)];
    f32 sinX = sampleX->mSin + fractionX * sampleX->mSinDelta;
    nw::math::SinCosSample* sampleZ = &sNwSinCosTable[(u8)(u16)toUInt(positiveIndexZ)];
    f32 sinY = sampleY->mSin + fractionY * sampleY->mSinDelta;
    f32 cosY = sampleY->mCos + fractionY * sampleY->mCosDelta;
    f32 cos = sampleZ->mCos;
    f32 cosDelta = sampleZ->mCosDelta;
    f32 sinZ = sampleZ->mSin + fractionZ * sampleZ->mSinDelta;
    if (isNegativeX != 0) sinX = -sinX;
    f32 cosZ = cos + fractionZ * cosDelta;
    if (isNegativeY != 0) sinY = -sinY;
    s32 isNegativeZ = !(indexZ < 0.0f) ? 0 : 1;
    f32 sinXCosY = sinX * cosY;
    if (isNegativeZ != 0) sinZ = -sinZ;
    transform->mMtx.m[0][0] = cosZ * cosY;
    transform->mMtx.m[1][0] = sinZ * cosY;
    transform->mMtx.m[2][1] = sinXCosY;
    transform->mMtx.m[2][2] = cosX * cosY;
    transform->mMtx.m[0][1] = sinX * cosZ * sinY - cosX * sinZ;
    transform->mMtx.m[1][2] = cosX * sinZ * sinY - sinX * cosZ;
    transform->mMtx.m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
    transform->mMtx.m[1][1] = cosX * cosZ + sinX * sinZ * sinY;
    transform->mMtx.m[2][0] = -sinY;
    transform->mMtx.m[0][3] = 0.0f;
    transform->mMtx.m[1][3] = 0.0f;
    transform->mMtx.m[2][3] = 0.0f;
    f32 translateY = bone->mTranslate.y;
    f32 translateZ = bone->mTranslate.z;
    transform->mMtx.m[0][3] = bone->mTranslate.x;
    transform->mMtx.m[1][3] = translateY;
    transform->mMtx.m[2][3] = translateZ;
    s32 newFlags = transform->mFlags | 0x800;
    transform->mFlags = newFlags;
    s32 v7 = 1 & ~bone->mFlags;
    if (v7 == 0) transform->mFlags = newFlags | 32;
    s32 v8 = (((u32)isNegativeZ >= 0) != 0);
    s32 v9 = 2 & ~bone->mFlags;
    if (v9 == 0) {
        isNoTranslate = 1;
        transform->mFlags |= 0x100;
    }
    s32 v10 = 4 & ~bone->mFlags;
    if (v10 == 0) {
        isNoRotate = 1;
        transform->mFlags |= 128;
    }
    s32 v11 = ((v8 != 0) != 0);
    s32 v12 = 8 & ~bone->mFlags;
    if (v12 == 0) transform->mFlags |= 0x200;
    if ((s32)(16 & ~bone->mFlags) == 0) transform->mFlags |= 0x400;
    if ((isNoTranslate & isNoRotate) != 0) transform->mFlags |= 64;
}

void nw::gfx::SkeletalModel::bindSkeletalAnimTargets(nw::gfx::AnimGroup* animGroup, bool isTargetWorldMatrix)
{
    nw::ut::ResDictionary* dictionaryHandle;
    s32 memberIndex;
    s32 bone;
    s32 memberNum = animGroup->mResAnimGroup->mMemberNum;
    for (memberIndex = 0; memberIndex < memberNum; memberIndex++) {
        nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
        s32 membersOffset = resAnimGroup->mMembersOffset;
        s32 member = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
        if (member != 0) {
            s32 memberNode = member + (memberIndex << 4);
            s32 memberOffset = field<s32>(memberNode, 0x28);
            member = memberOffset == 0 ? 0 : memberNode + memberOffset + 0x28;
        }
        nw::gfx::ResSkeleton* resource = mSkeleton->mResource;
        s32 nameOffset = field<s32>(member, 0x4);
        const char* boneName = nameOffset != 0 ? (const char*)(nameOffset + member + 4) : (const char*)nameOffset;
        s32 bonesOffset = resource->mBonesOffset;
        s32 boneDictionary = (s32)(bonesOffset == 0 ? NULL : (u8*)resource + bonesOffset + 0x1C);
        const char* searchedName = (const char*)boneDictionary;
        s32 v6 = 0;
        if ((u32)(s32)searchedName != (u32)v6) {
            searchedName = boneName;
            v6 = 0;
        }
        dictionaryHandle = (nw::ut::ResDictionary*)boneDictionary;
        if ((u32)(s32)searchedName != (u32)v6) {
            nw::ut::ResDictionaryNode* boneNode = nw::ut::findDictionaryNode(&dictionaryHandle, boneName, strlen(boneName));
            if (boneNode) {
                s32 boneOffset = field<s32>(boneNode, 0xC);
                bone = (s32)(boneOffset == 0 ? NULL : (u8*)boneNode + boneOffset + 0xC);
                goto L33;
            }
        }
        bone = 0;
    L33:;
        s32 boneIndex = field<s32>(bone, 0x8);
        nw::gfx::Skeleton* skeleton = mSkeleton;
        if (!isTargetWorldMatrix) {
            nw::gfx::TransformPose* localTransformPose = skeleton->getLocalTransformPose();
            animGroup->mTargetsBegin[memberIndex] = &localTransformPose->mBegin[boneIndex];
        } else {
            nw::gfx::MatrixPose* worldMatrixPose = skeleton->getWorldMatrixPose();
            animGroup->mTargetsBegin[memberIndex] = &worldMatrixPose->mBegin[boneIndex];
        }
    }
    mSkeletalAnimGroup->mIsTargetWorldMatrix = isTargetWorldMatrix;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::SkeletalModel::getRuntimeTypeInfo()
{
    return &sSkeletalModelTypeInfo;
}
