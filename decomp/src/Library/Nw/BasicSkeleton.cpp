#include "Library/Nw/TransformPose.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/BasicSkeleton.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/CalculatedTransformIdentity.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/MatrixPose.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/SkeletonUpdaterUpdate.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

extern u8 data_003D82D0[];
extern u8 data_003D86BC[];

nw::gfx::MatrixPose* nw::gfx::BasicSkeleton::getWorldMatrixPose()
{
    return &mWorldMatrixPose;
}

void** nw::gfx::BasicSkeleton::getOriginalPose()
{
    return (void**)&mOriginalPose;
}

nw::gfx::MatrixPose* nw::gfx::BasicSkeleton::getSkinningMatrixPose()
{
    return &mSkinningMatrixPose;
}

nw::gfx::TransformPose* nw::gfx::BasicSkeleton::getLocalTransformPose()
{
    return &mLocalTransformPose;
}

nw::gfx::TransformPose* nw::gfx::BasicSkeleton::getWorldTransformPose()
{
    return &mWorldTransformPose;
}

nw::gfx::BasicSkeleton* nw::gfx::BasicSkeleton::create(nw::gfx::ResSkeleton* resource, s32 maxCallbackNum, bool isFixedSizeMemory, nw::gfx::TransformPose* localTransformPose, nw::os::IAllocator* allocator)
{
    sead::Matrix34f identityMatrix;
    sead::Matrix34f transformMatrix;
    sead::Vector3f scale;
    s32 worldTransforms;
    nw::os::IAllocator* poseAllocator;
    s32 v37;
    s32 worldMatrices;
    s32 v41;
    s32 m;
    s32 v51;
    s32 v58;
    s32 skinningMatrices;
    nw::gfx::Skeleton* newSkeleton = (nw::gfx::Skeleton*)vcall<s32>(allocator, 0x8, 0x60, 4);
    s32 boneNum = resource->mBoneNum;
    if (boneNum == 0) {
        worldTransforms = 0;
    } else {
        worldTransforms = vcall<s32>(allocator, 0x8, boneNum << 6, 32);
    }
    s32 boneNum2 = resource->mBoneNum;
    s32 worldTransformsEnd = worldTransforms;
    if (boneNum2 == 0) {
        worldMatrices = 0;
    } else {
        worldMatrices = vcall<s32>(allocator, 0x8, boneNum2 * 0x30, 32);
    }
    s32 boneNum3 = resource->mBoneNum;
    s32 worldMatricesEnd = worldMatrices;
    if (boneNum3 == 0) {
        skinningMatrices = 0;
    } else {
        skinningMatrices = vcall<s32>(allocator, 0x8, boneNum3 * 0x30, 32);
    }
    s32 skinningMatricesEnd = skinningMatrices;
    for (s32 boneIndex = 0; resource->mBoneNum > boneIndex; boneIndex++) {
        if ((sIdentityTransformGuard & 1) == 0 && __cxa_guard_acquire(&sIdentityTransformGuard)) {
            nn::math::MTX34Copy(&sIdentityTransform.mMtx, nn::math::MTX34Identity());
            sIdentityTransform.mScale.x = 1.0f;
            sIdentityTransform.mScale.y = 1.0f;
            sIdentityTransform.mScale.z = 1.0f;
            sIdentityTransform.mFlags = 0x7E1;
        }
        nn::math::MTX34Copy(&transformMatrix, &sIdentityTransform.mMtx);
        scale = sIdentityTransform.mScale;
        sead::Matrix34f* worldTransform = (sead::Matrix34f*)worldTransformsEnd;
        worldTransformsEnd += 64;
        u32 transformFlags = sIdentityTransform.mFlags;
        if (worldTransform) {
            nn::math::MTX34Copy(worldTransform, &transformMatrix);
            copy<3>((u8*)worldTransform + 0x30, &scale);
            field<s32>(worldTransform, 0x3C) = transformFlags;
        }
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
        nn::math::MTX34Copy(&identityMatrix, &sIdentityMtx34);
        sead::Matrix34f* worldMatrix = (sead::Matrix34f*)worldMatricesEnd;
        worldMatricesEnd += 0x30;
        if (worldMatrix) nn::math::MTX34Copy(worldMatrix, &identityMatrix);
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
        nn::math::MTX34Copy(&identityMatrix, &sIdentityMtx34);
        sead::Matrix34f* skinningMatrix = (sead::Matrix34f*)skinningMatricesEnd;
        skinningMatricesEnd += 0x30;
        if (skinningMatrix) nn::math::MTX34Copy(skinningMatrix, &identityMatrix);
    }
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    if (newSkeleton) {
        v23 = 1;
        poseAllocator = localTransformPose->mAllocator;
        nw::gfx::CalculatedTransform* localTransforms = localTransformPose->mBegin;
        nw::gfx::CalculatedTransform* localTransformsEnd = localTransformPose->mEnd;
        u32 localTransformCapacity = localTransformPose->mCapacity;
        localTransformPose->mBegin = NULL;
        localTransformPose->mEnd = NULL;
        localTransformPose->mCapacity &= (s32)0xC0000000;
        v26 = 1;
        s32 ownWorldTransformsEnd = worldTransformsEnd;
        v24 = 1;
        s32 ownWorldTransforms = worldTransforms;
        worldTransforms = 0;
        worldTransformsEnd = 0;
        s32 ownWorldMatricesEnd = worldMatricesEnd;
        worldMatricesEnd = 0;
        s32 ownWorldMatrices = worldMatrices;
        worldMatrices = 0;
        s32 ownSkinningMatricesEnd = skinningMatricesEnd;
        s32 ownSkinningMatrices = skinningMatrices;
        skinningMatrices = 0;
        v25 = v23;
        newSkeleton->mAllocator = allocator;
        newSkeleton->mResource = resource;
        field<s32>(newSkeleton, 0x0) = (s32)data_003D86BC;
        newSkeleton->mPreCalculateCallbacks = NULL;
        newSkeleton->mPostCalculateCallbacks = NULL;
        newSkeleton->mIsCalculated = false;
        newSkeleton->mModel = NULL;
        newSkeleton->createCallbacks(allocator, maxCallbackNum, isFixedSizeMemory);
        field<s32>(newSkeleton, 0x0) = (s32)data_003D82D0;
        field<s32>(newSkeleton, 0x1C) = (s32)poseAllocator;
        field<s32>(newSkeleton, 0x20) = (s32)localTransforms;
        field<s32>(newSkeleton, 0x24) = (s32)localTransformsEnd;
        field<s32>(newSkeleton, 0x28) = localTransformCapacity;
        field<s32>(newSkeleton, 0x2C) = (s32)allocator;
        field<s32>(newSkeleton, 0x30) = ownWorldTransforms;
        field<s32>(newSkeleton, 0x34) = ownWorldTransformsEnd;
        field<s32>(newSkeleton, 0x38) = (0 & (s32)0xC0000000 | boneNum) & 0x3FFFFFFF;
        field<s32>(newSkeleton, 0x3C) = (s32)allocator;
        skinningMatricesEnd = 0;
        field<s32>(newSkeleton, 0x40) = ownWorldMatrices;
        field<s32>(newSkeleton, 0x44) = ownWorldMatricesEnd;
        field<s32>(newSkeleton, 0x48) = (0 & (s32)0xC0000000 | boneNum2) & 0x3FFFFFFF;
        field<s32>(newSkeleton, 0x4C) = (s32)allocator;
        field<s32>(newSkeleton, 0x50) = ownSkinningMatrices;
        field<s32>(newSkeleton, 0x54) = ownSkinningMatricesEnd;
        field<s32>(newSkeleton, 0x58) = (0 & (s32)0xC0000000 | boneNum3) & 0x3FFFFFFF;
        field<s32>(newSkeleton, 0x5C) = (s32)resource;
    }
    if (v25 != 0) {
        s32 j = 1;
        s32 v36 = (s32)(((s64)0x2AAAAAAB * 0) >> 32);
        if ((v36 >> 3) - (v36 >> 0x1F) + 1 > 1) {
            do {
                v37 = (s32)(((s64)0x2AAAAAAB * 0) >> 32);
                j++;
            } while ((v37 >> 3) - (v37 >> 0x1F) + 1 > j);
        }
        if (false) vcall<void>(allocator, 0xC, 0);
    }
    if (v23 != 0) {
        s32 k = 1;
        s32 v40 = (s32)(((s64)0x2AAAAAAB * 0) >> 32);
        if ((v40 >> 3) - (v40 >> 0x1F) + 1 > 1) {
            do {
                v41 = (s32)(((s64)0x2AAAAAAB * 0) >> 32);
                k++;
            } while ((v41 >> 3) - (v41 >> 0x1F) + 1 > k);
        }
        if (false) vcall<void>(allocator, 0xC, 0);
    }
    if (v24 != 0) {
        for (m = 1; (0 >> 6) + 1 > m; m++) {
        }
        if (false) vcall<void>(allocator, 0xC, 0);
    }
    if (v26 != 0) {
        for (s32 n = 1; (0 >> 6) + 1 > n; n++) {
        }
        if (false) vcall<void>(poseAllocator, 0xC, 0);
    }
    s32 v48 = 1;
    s32 v49 = skinningMatricesEnd - skinningMatrices;
    s32 v50 = (s32)(((s64)0x2AAAAAAB * v49) >> 32);
    if ((v50 >> 3) - (v50 >> 0x1F) + 1 > 1) {
        do {
            v51 = (s32)(((s64)0x2AAAAAAB * v49) >> 32);
            v48++;
        } while ((v51 >> 3) - (v51 >> 0x1F) + 1 > v48);
    }
    if (allocator) {
        s32 v52 = skinningMatrices;
        if (v52 != 0) vcall<void>(allocator, 0xC, v52);
    }
    s32 v55 = 1;
    s32 v56 = worldMatricesEnd - worldMatrices;
    s32 v57 = (s32)(((s64)0x2AAAAAAB * v56) >> 32);
    if ((v57 >> 3) - (v57 >> 0x1F) + 1 > 1) {
        do {
            v58 = (s32)(((s64)0x2AAAAAAB * v56) >> 32);
            v55++;
        } while ((v58 >> 3) - (v58 >> 0x1F) + 1 > v55);
    }
    if (allocator) {
        s32 v59 = worldMatrices;
        if (v59 != 0) vcall<void>(allocator, 0xC, v59);
    }
    s32 v63 = worldTransformsEnd - worldTransforms;
    for (s32 v62 = 1; (v63 >> 6) + 1 > v62; v62++) {
    }
    if (allocator) {
        s32 v64 = worldTransforms;
        if (v64 != 0) vcall<void>(allocator, 0xC, v64);
    }
    return (nw::gfx::BasicSkeleton*)newSkeleton;
}

nw::gfx::BasicSkeleton::~BasicSkeleton()
{
    s32 v2;
    s32 v6;
    sead::Matrix34f* begin = mSkinningMatrixPose.mBegin;
    sead::Matrix34f* end = mSkinningMatrixPose.mEnd;
    s32 i = 1;
    s32 v = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)end + -(s32)begin)) >> 32);
    if ((v >> 3) - (v >> 0x1F) + 1 > 1) {
        do {
            i++;
            v2 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)end + -(s32)begin)) >> 32);
        } while ((v2 >> 3) - (v2 >> 0x1F) + 1 > i);
    }
    mSkinningMatrixPose.mEnd = begin;
    nw::os::IAllocator* allocator = mSkinningMatrixPose.mAllocator;
    if (allocator && begin) vcall<void>(allocator, 0xC, (s32)begin);
    s32 j = 1;
    sead::Matrix34f* begin2 = mWorldMatrixPose.mBegin;
    sead::Matrix34f* end2 = mWorldMatrixPose.mEnd;
    s32 v5 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)end2 + -(s32)begin2)) >> 32);
    if ((v5 >> 3) - (v5 >> 0x1F) + 1 > 1) {
        do {
            j++;
            v6 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)end2 + -(s32)begin2)) >> 32);
        } while ((v6 >> 3) - (v6 >> 0x1F) + 1 > j);
    }
    mWorldMatrixPose.mEnd = begin2;
    nw::os::IAllocator* allocator2 = mWorldMatrixPose.mAllocator;
    if (allocator2 && begin2) vcall<void>(allocator2, 0xC, (s32)begin2);
    s32 k = 1;
    nw::gfx::CalculatedTransform* begin3 = mWorldTransformPose.mBegin;
    nw::gfx::CalculatedTransform* end3 = mWorldTransformPose.mEnd;
    s32 v9 = k;
    if (k + ((s32)((u8*)end3 + -(s32)begin3) >> 6) > 1) {
        do {
            k++;
        } while (v9 + ((s32)((u8*)end3 + -(s32)begin3) >> 6) > k);
    }
    mWorldTransformPose.mEnd = begin3;
    nw::os::IAllocator* allocator3 = mWorldTransformPose.mAllocator;
    if (allocator3 && begin3) vcall<void>(allocator3, 0xC, (s32)begin3);
    nw::gfx::CalculatedTransform* begin4 = mLocalTransformPose.mBegin;
    nw::gfx::CalculatedTransform* end4 = mLocalTransformPose.mEnd;
    for (s32 m = 1; v9 + ((s32)((u8*)end4 + -(s32)begin4) >> 6) > m; m++) {
    }
    mLocalTransformPose.mEnd = begin4;
    nw::os::IAllocator* allocator4 = mLocalTransformPose.mAllocator;
    if (allocator4 && begin4) vcall<void>(allocator4, 0xC, (s32)begin4);
}

void nw::gfx::Skeleton::createCallbacks(nw::os::IAllocator* allocator, s32 maxCallbackNum, bool isFixedSizeMemory)
{
    s32 postCallbacks;
    s32 postArray;
    s32 postCapacity;
    s32 v = 0;
    if (!isFixedSizeMemory) {
        s32 growingPreCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4, isFixedSizeMemory);
        if (growingPreCallbacks == 0) {
            growingPreCallbacks = v;
        } else {
            field<s32>(growingPreCallbacks, 0x0) = (s32)allocator;
            field<s32>(growingPreCallbacks, 0x4) = (s32)allocator;
            field<s32>(growingPreCallbacks, 0x8) = v;
            field<s32>(growingPreCallbacks, 0xC) = v;
            field<s32>(growingPreCallbacks, 0x10) = 0x40000000;
        }
        mPreCalculateCallbacks = (nw::ut::MoveArray*)growingPreCallbacks;
        s32 growingPostCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (growingPostCallbacks != 0) {
            postCallbacks = growingPostCallbacks;
            field<s32>(growingPostCallbacks, 0x0) = (s32)allocator;
            postArray = growingPostCallbacks + 4;
            field<s32>(postArray, 0x0) = (s32)allocator;
            field<s32>(postArray, 0x4) = v;
            field<s32>(postArray, 0x8) = v;
            postCapacity = 0x40000000;
            goto L87;
        }
    } else {
        if (maxCallbackNum != 0) {
            s32 fixedPreCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4, isFixedSizeMemory);
            if (fixedPreCallbacks == 0) {
                fixedPreCallbacks = v;
            } else {
                s32 preElements = vcall<s32>(allocator, 0x8, maxCallbackNum << 2, 4);
                if (preElements == 0) {
                    vcall<void>(allocator, 0xC, fixedPreCallbacks);
                    fixedPreCallbacks = v;
                } else {
                    field<s32>(fixedPreCallbacks, 0x0) = (s32)allocator;
                    field<s32>(fixedPreCallbacks, 0x8) = preElements;
                    field<s32>(fixedPreCallbacks, 0x4) = (s32)allocator;
                    field<s32>(fixedPreCallbacks, 0xC) = preElements;
                    field<s32>(fixedPreCallbacks, 0x10) = (field<s32>(fixedPreCallbacks, 0x10) & (s32)0xC0000000 | maxCallbackNum) & 0x3FFFFFFF;
                }
            }
            mPreCalculateCallbacks = (nw::ut::MoveArray*)fixedPreCallbacks;
            s32 fixedPostCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
            if (fixedPostCallbacks != 0) {
                s32 postElements = vcall<s32>(allocator, 0x8, maxCallbackNum << 2, 4);
                if (postElements == 0) {
                    vcall<void>(allocator, 0xC, fixedPostCallbacks);
                } else {
                    field<s32>(fixedPostCallbacks, 0x0) = (s32)allocator;
                    field<s32>(fixedPostCallbacks, 0x8) = postElements;
                    field<s32>(fixedPostCallbacks, 0x4) = (s32)allocator;
                    field<s32>(fixedPostCallbacks, 0xC) = postElements;
                    v = fixedPostCallbacks;
                    field<s32>(fixedPostCallbacks, 0x10) = (field<s32>(fixedPostCallbacks, 0x10) & (s32)0xC0000000 | maxCallbackNum) & 0x3FFFFFFF;
                }
            }
            mPostCalculateCallbacks = (nw::ut::MoveArray*)v;
            return;
        }
        s32 emptyPreCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4, isFixedSizeMemory);
        if (emptyPreCallbacks == 0) {
            emptyPreCallbacks = v;
        } else {
            field<s32>(emptyPreCallbacks, 0x0) = (s32)allocator;
            field<s32>(emptyPreCallbacks, 0x4) = (s32)allocator;
            field<s32>(emptyPreCallbacks, 0x8) = v;
            field<s32>(emptyPreCallbacks, 0xC) = v;
            field<s32>(emptyPreCallbacks, 0x10) = 0;
        }
        mPreCalculateCallbacks = (nw::ut::MoveArray*)emptyPreCallbacks;
        s32 emptyPostCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (emptyPostCallbacks != 0) {
            postCallbacks = emptyPostCallbacks;
            field<s32>(emptyPostCallbacks, 0x0) = (s32)allocator;
            postArray = emptyPostCallbacks + 4;
            field<s32>(postArray, 0x0) = (s32)allocator;
            field<s32>(postArray, 0x4) = v;
            field<s32>(postArray, 0x8) = v;
            postCapacity = 0;
            goto L87;
        }
    }
    postCallbacks = v;
    goto L88;
L87:;
    field<s32>(postArray, 0xC) = postCapacity;
L88:;
    mPostCalculateCallbacks = (nw::ut::MoveArray*)postCallbacks;
}

nw::gfx::MatrixPose* nw::gfx::BasicSkeleton::getConstWorldMatrixPose()
{
    return &mWorldMatrixPose;
}

sead::RuntimeTypeInfo::Interface* nw::gfx::BasicSkeleton::getRuntimeTypeInfo()
{
    return (sead::RuntimeTypeInfo::Interface*)&sBasicSkeletonTypeInfo;
}
