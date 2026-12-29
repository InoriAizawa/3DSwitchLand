#include "Library/Camera/AnimCameraInit.hpp"

#include "Library/Camera/AnimCamera.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::AnimCamera::initAnim(al::Resource* resource, const char* animName, sead::Matrix34f* baseMtx, f32 stereovisionDistance, f32 stereovisionDepth, f32 nearClipDistance, f32 farClipDistance)
{
    s32 b80[6];
    nw::gfx::SceneBuilder sceneBuilder;
    s32 b34[1];
    s32 v13;
    void* p2;
    mResource = resource;
    mBaseMtx = baseMtx;
    al::LayoutAllocator layoutAllocator(sead::Heap::getCurrent());
    for (s32 v = 0; mResource->mGraphicsFile->mData->mCameraNum > v; v++) {
        nw::gfx::ResGraphicsFileData* data = resource->mGraphicsFile->mData;
        s32 camerasOffset = data->mCamerasOffset;
        s32 v2 = (s32)(camerasOffset != 0 ? (u8*)data + camerasOffset + 0x48 : NULL);
        if (v2 != 0) {
            s32 v3 = v2 + (v << 4);
            s32 v4 = field<s32>(v3, 0x28);
            v2 = v4 == 0 ? 0 : v3 + v4 + 0x28;
        }
        s32 v5 = v2;
        s32 v6 = field<s32>(v2, 0xC);
        bool v7 = al::isEqualString(v6 != 0 ? (const char*)(v2 + v6 + 0xC) : NULL, animName);
        if (v7) {
            sceneBuilder.mIsFixedSizeMemory = true;
            sceneBuilder.mMaxChildNum = 8;
            sceneBuilder.mMaxCallbackNum = 4;
            sceneBuilder.mBufferOption = cMaterialBufferOption_None;
            sceneBuilder.mSharedMaterialModel = NULL;
            sceneBuilder.mSharedMeshNodeVisibilityModel = NULL;
            sceneBuilder.mMaxAnimObjectNumPerGroup = 1;
            sceneBuilder.mAdditionalParticleSetNum = 0;
            sceneBuilder.mIsAnimationEnabled = true;
            sceneBuilder.mResource = (nw::gfx::ResTransformNode*)v5;
            nw::gfx::SceneNode* sceneNode = sceneBuilder.create((nw::os::IAllocator*)&layoutAllocator, (nw::os::IAllocator*)&layoutAllocator);
            if (sceneNode) {
                nw::ut::internal::RuntimeTypeInfo* parent = sceneNode->getRuntimeTypeInfo();
                while (parent != &sSceneNodeTypeInfo) {
                    parent = parent->mParent;
                    if (!parent) goto L54;
                }
                if (sceneNode) {
                    nw::ut::internal::RuntimeTypeInfo* parent2 = sceneNode->getRuntimeTypeInfo();
                    do {
                        if (parent2 == &sCameraTypeInfo) goto L55;
                        parent2 = parent2->mParent;
                    } while (parent2);
                }
            }
        L54:;
            sceneNode = NULL;
        L55:;
            mGfxCamera = (nw::gfx::Camera*)sceneNode;
            break;
        }
    }
    if (!mGfxCamera) return;
    s32 i = 0;
    for (;;) {
        if (mResource->mGraphicsFile->mData->mCameraAnimNum > i) {
            nw::gfx::ResGraphicsFileData* data2 = resource->mGraphicsFile->mData;
            s32 cameraAnimsOffset = data2->mCameraAnimsOffset;
            s32 v10 = (s32)(cameraAnimsOffset != 0 ? (u8*)data2 + cameraAnimsOffset + 0x80 : NULL);
            if (v10 != 0) {
                s32 v11 = v10 + (i << 4);
                s32 v12 = field<s32>(v11, 0x28);
                v10 = v12 == 0 ? 0 : v11 + v12 + 0x28;
            }
            v13 = v10;
            s32 v14 = field<s32>(v10, 0x8);
            bool v15 = al::isEqualString(v14 != 0 ? (const char*)(v10 + v14 + 8) : NULL, animName);
            if (v15) break;
            i++;
            continue;
        }
    LAF:;
        mWorldMatrixUpdater = nw::gfx::WorldMatrixUpdater::create((s32)b34, (nw::os::IAllocator*)&layoutAllocator);
        void* p3 = operator new(0x14);
        if (p3) {
            field<f32>(p3, 0x0) = 45.0f;
            field<f32>(p3, 0x4) = stereovisionDistance;
            field<f32>(p3, 0x8) = stereovisionDepth;
            field<f32>(p3, 0xC) = nearClipDistance;
            field<f32>(p3, 0x10) = farClipDistance;
        }
        mVisionParam = (al::CameraParamVision*)p3;
        return;
    }
    nw::gfx::AnimGroup* animGroup = mGfxCamera->mAnimGroup;
    field<s32>(b80, 0x4) = 64;
    field<s32>(b80, 0x8) = 64;
    field<u8>(b80, 0xC) = 0;
    field<s32>(b80, 0x0) = v13;
    field<s32>(b80, 0x4) = animGroup->mResAnimGroup->mMemberNum;
    s32 v17 = field<s32>(v13, 0x18);
    field<u8>(b80, 0xC) = 1;
    field<s32>(b80, 0x8) = v17;
    void* p = layoutAllocator.alloc(0x74, 4);
    if (!p) {
        p2 = NULL;
    } else {
        new (p) nw::gfx::AnimEvaluator((nw::os::IAllocator*)&layoutAllocator);
        p2 = p;
        ((nw::gfx::AnimEvaluator*)p2)->initialize((nw::anim::ResAnim**)b80, field<s32>(b80, 0x4), field<s32>(b80, 0x8), field<s8>(b80, 0xC));
    }
    vcall<void>(p2, 0xC, (s32)mGfxCamera->mAnimGroup);
    nw::gfx::Camera* gfxCamera = mGfxCamera;
    bool v24 = gfxCamera->isAnimCompatible((nw::gfx::AnimEvaluator*)p2);
    if (!v24) goto LAF;
    nw::gfx::AnimBinding* animBinding = gfxCamera->mAnimBinding;
    if ((s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2 <= 0 || animBinding->mMaxAnimObjectNumPerGroup <= 0) goto LAF;
    *animBinding->mAnimObjectsBegin = p2;
    goto LAF;
}
