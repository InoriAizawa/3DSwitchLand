#include "Library/Nw/CameraDynamicBuilder.hpp"

#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Fog/ViewUpdater.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AimTargetViewUpdater.hpp"
#include "Library/Nw/AnimBlender.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/FrustumProjectionUpdater.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/LookAtTargetViewUpdater.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/OrthoProjectionUpdater.hpp"
#include "Library/Nw/PerspectiveProjectionUpdater.hpp"
#include "Library/Nw/ProjectionUpdaterHolder.hpp"
#include "Library/Nw/ResAimTargetViewUpdater.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResFrustumProjectionUpdater.hpp"
#include "Library/Nw/ResLightingLookupTable.hpp"
#include "Library/Nw/ResLookAtTargetViewUpdater.hpp"
#include "Library/Nw/ResOrthoProjectionUpdater.hpp"
#include "Library/Nw/ResRotateViewUpdater.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RotateViewUpdater.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Nw/ViewUpdaterHolder.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

s32 nw::gfx::Camera::initialize(nw::os::IAllocator* allocator)
{
    s32 result = nw::gfx::TransformNode::initialize(allocator) | 0;
    s32 v3 = result;
    if ((result & (s32)0x80000000) >= 0) {
        s32 createResult = v3 | createOriginalValue(allocator);
        result = createAnimGroup(allocator) | createResult;
    }
    return result;
}

s32 nw::gfx::Camera::createOriginalValue(nw::os::IAllocator* allocator)
{
    s32 clone;
    s32 projectionUpdaterOffset2;
    s32 projectionUpdaterBase;
    s32 resProjectionUpdater;
    nw::gfx::ResTransformNode* resource = mResource;
    s32 memory = vcall<s32>(allocator, 0x8, 0xC8, 4);
    if (memory == 0) {
        clone = 0;
    } else {
        s32* p = &resource->mChildNum;
        copy<8>((void*)memory, resource);
        resource = (nw::gfx::ResTransformNode*)&p[-8];
        copy<4>((void*)(memory + 32), p);
        clone = memory;
        copy<6>((void*)(clone + 0x30), &resource->mScale);
        copy<3>((void*)(clone + 0x48), &resource->mTranslate);
        nn::math::MTX34Copy((sead::Matrix34f*)(clone + 0x54), &resource->mLocalMtx);
        nn::math::MTX34Copy((sead::Matrix34f*)(clone + 0x84), &resource->mWorldMtx);
        field<s32>(clone, 0xB4) = field<s32>(resource, 0xB4);
        field<s32>(clone, 0xB8) = field<s32>(resource, 0xB8);
        field<s32>(clone, 0xBC) = field<s32>(resource, 0xBC);
        field<s32>(clone, 0xC0) = field<s32>(resource, 0xC0);
        field<f32>(clone, 0xC4) = field<f32>(resource, 0xC4);
    }
    field<s32>(clone, 0xBC) = 0;
    field<s32>(clone, 0xC0) = 0;
    s32 viewUpdater = 0;
    s32 viewUpdaterType = (u8)field<s32>(resource, 0xB4);
    if (viewUpdaterType == 0) {
        viewUpdater = vcall<s32>(allocator, 0x8, 0x18, 4);
        if (viewUpdater != 0) {
            s32 viewUpdaterOffset = field<s32>(resource, 0xBC);
            copy<6>((void*)viewUpdater, viewUpdaterOffset == 0 ? NULL : (u8*)resource + viewUpdaterOffset + 0xBC);
        }
    } else if (viewUpdaterType == 1) {
        viewUpdater = vcall<s32>(allocator, 0x8, 32, 4);
        if (viewUpdater != 0) {
            s32 viewUpdaterOffset2 = field<s32>(resource, 0xBC);
            s32 v12 = (s32)(viewUpdaterOffset2 == 0 ? NULL : (u8*)resource + viewUpdaterOffset2 + 0xBC);
            copy<5>((void*)viewUpdater, (void*)v12);
            copy<3>((void*)(viewUpdater + 0x14), (void*)(v12 + 0x14));
        }
    } else if (viewUpdaterType == 2) {
        viewUpdater = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (viewUpdater != 0) {
            s32 viewUpdaterOffset3 = field<s32>(resource, 0xBC);
            copy<5>((void*)viewUpdater, viewUpdaterOffset3 == 0 ? NULL : (u8*)resource + viewUpdaterOffset3 + 0xBC);
        }
    }
    s32 v15 = viewUpdater;
    s32 viewUpdaterRef = clone + 0xBC;
    if (v15 != 0) {
        field<s32>(viewUpdaterRef, 0x0) = viewUpdater - viewUpdaterRef;
    } else {
        field<s32>(viewUpdaterRef, 0x0) = 0;
    }
    s32 projectionUpdater = 0;
    s32 projectionUpdaterType = (u8)field<s32>(resource, 0xB8);
    if (projectionUpdaterType == 0) {
        projectionUpdater = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (projectionUpdater != 0) {
            s32 projectionUpdaterOffset = field<s32>(resource, 0xC0);
            copy<5>((void*)projectionUpdater, projectionUpdaterOffset == 0 ? NULL : (u8*)resource + projectionUpdaterOffset + 0xC0);
        }
    } else {
        if (projectionUpdaterType == 1) {
            projectionUpdater = vcall<s32>(allocator, 0x8, 0x1C, 4);
            if (projectionUpdater == 0) goto LA2;
            projectionUpdaterOffset2 = field<s32>(resource, 0xC0);
            projectionUpdaterBase = (s32)((u8*)resource + 0xC0);
            if (projectionUpdaterOffset2 != 0) goto L9D;
        } else {
            if (projectionUpdaterType != 2) goto LA2;
            projectionUpdater = vcall<s32>(allocator, 0x8, 0x1C, 4);
            if (projectionUpdater == 0) goto LA2;
            projectionUpdaterOffset2 = field<s32>(resource, 0xC0);
            projectionUpdaterBase = (s32)((u8*)resource + 0xC0);
            if (projectionUpdaterOffset2 != 0) goto L9D;
        }
        resProjectionUpdater = 0;
        goto LA0;
    L9D:;
        resProjectionUpdater = projectionUpdaterOffset2 + projectionUpdaterBase;
    LA0:;
        copy<7>((void*)projectionUpdater, (void*)resProjectionUpdater);
    }
LA2:;
    s32 projectionUpdaterRef = clone + 0xC0;
    if (projectionUpdater != 0) {
        field<s32>(projectionUpdaterRef, 0x0) = projectionUpdater - projectionUpdaterRef;
    } else {
        field<s32>(projectionUpdaterRef, 0x0) = 0;
    }
    mOriginalResource = (nw::gfx::ResCamera*)clone;
    copy<9>(&mOriginalScale, &mResource->mScale);
    return 0;
}

nw::gfx::Camera* nw::gfx::CameraDynamicBuilder::create(nw::os::IAllocator* allocator)
{
    s32 work[11];
    nw::gfx::ProjectionUpdaterHolder projectionUpdaterHolder;
    nw::gfx::ViewUpdaterHolder viewUpdaterHolder;
    if (!mViewUpdater) {
        field<s32>(work, 0x0) = (s32)nw::gfx::LookAtTargetViewUpdater::createDynamic(allocator);
        field<u8>(work, 0x4) = 1;
        if ((u32)(s32)&mViewUpdater != (u32)(s32)work) {
            s32 newViewUpdater = field<s32>(work, 0x0);
            s32 isNewViewUpdaterOwner = field<s32>(work, 0x4);
            field<s32>(work, 0x0) = (s32)mViewUpdater;
            field<u8>(work, 0x4) = mIsViewUpdaterOwner;
            mViewUpdater = (nw::gfx::ViewUpdater*)newViewUpdater;
            mIsViewUpdaterOwner = isNewViewUpdaterOwner;
        }
        s32 oldViewUpdater = field<s32>(work, 0x0);
        if (oldViewUpdater != 0 && field<u8>(work, 0x4) != 0) {
            vcall<void>(oldViewUpdater, 0x0);
            s32 oldViewUpdaterAllocator = field<s32>(oldViewUpdater, 0x4);
            vcall<void>(oldViewUpdaterAllocator, 0xC, oldViewUpdater);
        }
    }
    if (!mProjectionUpdater) {
        field<s32>(work, 0x0) = (s32)nw::gfx::PerspectiveProjectionUpdater::createDynamic(allocator);
        field<u8>(work, 0x4) = 1;
        if ((u32)(s32)&mProjectionUpdater != (u32)(s32)work) {
            s32 newProjectionUpdater = field<s32>(work, 0x0);
            s32 isNewProjectionUpdaterOwner = field<s32>(work, 0x4);
            field<s32>(work, 0x0) = (s32)mProjectionUpdater;
            field<u8>(work, 0x4) = mIsProjectionUpdaterOwner;
            mProjectionUpdater = (nw::gfx::ProjectionUpdater*)newProjectionUpdater;
            mIsProjectionUpdaterOwner = isNewProjectionUpdaterOwner;
        }
        s32 oldProjectionUpdater = field<s32>(work, 0x0);
        if (oldProjectionUpdater != 0 && field<u8>(work, 0x4) != 0) {
            vcall<void>(oldProjectionUpdater, 0x0);
            s32 oldProjectionUpdaterAllocator = field<s32>(oldProjectionUpdater, 0x4);
            vcall<void>(oldProjectionUpdaterAllocator, 0xC, oldProjectionUpdater);
        }
    }
    s32 clearPos = vcall<s32>(allocator, 0x8, 0xC8, 4);
    nw::gfx::ResTransformNode* resTransformNode = (nw::gfx::ResTransformNode*)clearPos;
    s32 i = 0xC8;
    do {
        i--;
        field<u8>(clearPos, 0x0) = 0;
        clearPos++;
    } while (i != 0);
    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
    s32 resViewUpdater = vcall<s32>(viewUpdater, 0x10);
    if (resViewUpdater != 0) {
        field<s32>(resTransformNode, 0xBC) = resViewUpdater - (s32)((u8*)resTransformNode + 0xBC);
    } else {
        field<s32>(resTransformNode, 0xBC) = 0;
    }
    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
    s32 resProjectionUpdater = vcall<s32>(projectionUpdater, 0x10);
    if (resProjectionUpdater != 0) {
        field<s32>(resTransformNode, 0xC0) = resProjectionUpdater - (s32)((u8*)resTransformNode + 0xC0);
    } else {
        field<s32>(resTransformNode, 0xC0) = 0;
    }
    nw::gfx::ViewUpdater* viewUpdater2 = mViewUpdater;
    s32 resViewUpdater2 = vcall<s32>(viewUpdater2, 0x10);
    s32 viewUpdaterTypeInfo = field<s32>(resViewUpdater2, 0x0);
    if (viewUpdaterTypeInfo == (s32)(s32)0x80000000) {
        field<s32>(resTransformNode, 0xB4) = 0;
    } else if (viewUpdaterTypeInfo == 0x20000000) {
        field<s32>(resTransformNode, 0xB4) = 2;
    } else if (viewUpdaterTypeInfo == 0x40000000) {
        field<s32>(resTransformNode, 0xB4) = 1;
    }
    nw::gfx::ProjectionUpdater* projectionUpdater2 = mProjectionUpdater;
    s32 resProjectionUpdater2 = vcall<s32>(projectionUpdater2, 0x10);
    s32 projectionUpdaterTypeInfo = field<s32>(resProjectionUpdater2, 0x0);
    if (projectionUpdaterTypeInfo == (s32)(s32)0x80000000) {
        field<s32>(resTransformNode, 0xB8) = 1;
    } else if (projectionUpdaterTypeInfo == 0x20000000) {
        field<s32>(resTransformNode, 0xB8) = 0;
    } else if (projectionUpdaterTypeInfo == 0x40000000) {
        field<s32>(resTransformNode, 0xB8) = 2;
    }
    resTransformNode->mTypeInfo = 0x4000000A;
    resTransformNode->mRevision = 0x7010000;
    resTransformNode->mSignature = 0x4E465443;
    resTransformNode->mMetaDataNum = 0;
    resTransformNode->mMetaDataOffset = 0;
    resTransformNode->mNameOffset = 0;
    resTransformNode->mChildNum = 0;
    resTransformNode->mChildrenOffset = 0;
    resTransformNode->mAnimGroupNum = 0;
    resTransformNode->mAnimGroupsOffset = 0;
    field<f32>(work, 0x20) = 1.0f;
    field<f32>(work, 0x24) = 1.0f;
    field<f32>(work, 0x28) = 1.0f;
    field<f32>(work, 0x14) = 0.0f;
    field<f32>(work, 0x18) = 0.0f;
    field<f32>(work, 0x1C) = 0.0f;
    field<f32>(work, 0x8) = 0.0f;
    field<f32>(work, 0xC) = 0.0f;
    field<f32>(work, 0x10) = 0.0f;
    copy<3>(&resTransformNode->mScale, (void*)((s32)work + 32));
    copy<3>(&resTransformNode->mRotate, (void*)((s32)work + 0x14));
    copy<3>(&resTransformNode->mTranslate, (void*)((s32)work + 8));
    sead::Matrix34f* matrix34f = nn::math::MTX34Identity();
    copy<6>(&resTransformNode->mWorldMtx, matrix34f);
    copy<6>(&resTransformNode->mWorldMtx.m[1][2], &matrix34f->m[1][2]);
    resTransformNode->mFlags |= 1;
    nw::gfx::Camera* newCamera = (nw::gfx::Camera*)vcall<s32>(allocator, 0x8, 0x29C, 4);
    s32 isProjectionHolderUsed = 0;
    s32 isViewHolderUsed = isProjectionHolderUsed;
    if (newCamera) {
        isProjectionHolderUsed = 1;
        projectionUpdaterHolder.mProjectionUpdater = mProjectionUpdater;
        isViewHolderUsed = isProjectionHolderUsed;
        projectionUpdaterHolder.mIsOwner = mIsProjectionUpdaterOwner;
        mProjectionUpdater = NULL;
        viewUpdaterHolder.mViewUpdater = mViewUpdater;
        viewUpdaterHolder.mIsOwner = mIsViewUpdaterOwner;
        mViewUpdater = NULL;
        field<s32>(work, 0x0) = isProjectionHolderUsed;
        new (newCamera) nw::gfx::Camera(allocator, resTransformNode, mDescription, 0.0f, &viewUpdaterHolder, &projectionUpdaterHolder, field<s32>(work, 0x0));
    }
    nw::gfx::Camera* camera = newCamera;
    if (isViewHolderUsed != 0) {
        nw::gfx::ViewUpdater* viewUpdater3 = viewUpdaterHolder.mViewUpdater;
        if (viewUpdater3 && viewUpdaterHolder.mIsOwner) {
            vcall<void>(viewUpdater3, 0x0);
            nw::os::IAllocator* allocator2 = viewUpdater3->mAllocator;
            vcall<void>(allocator2, 0xC, (s32)viewUpdater3);
        }
    }
    if (isProjectionHolderUsed != 0) {
        nw::gfx::ProjectionUpdater* projectionUpdater3 = projectionUpdaterHolder.mProjectionUpdater;
        if (projectionUpdater3 && projectionUpdaterHolder.mIsOwner) {
            vcall<void>(projectionUpdater3, 0x0);
            nw::os::IAllocator* allocator3 = projectionUpdater3->mAllocator;
            vcall<void>(allocator3, 0xC, (s32)projectionUpdater3);
        }
    }
    camera->initialize(allocator);
    return camera;
}

s32 nw::gfx::Camera::createAnimGroup(nw::os::IAllocator* allocator)
{
    s32 b24[1];
    s32 viewUpdaterOffset;
    s32* updaterOffsetRef;
    s32 i;
    s32 resAnimGroupAddress;
    nw::gfx::AnimGroup* animGroup2;
    s32 member;
    nw::gfx::Camera* targetObject;
    s32 v = 0;
    s32 result = v;
    if (mAnimBinding) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 animGroupsOffset = resource->mAnimGroupsOffset;
        s32 animGroups = (s32)(animGroupsOffset == 0 ? (u8*)(void*)v : (u8*)resource + animGroupsOffset + 0x2C);
        if (animGroups == 0) {
            resAnimGroupAddress = 0;
        } else {
            s32 resAnimGroupOffset = field<s32>(animGroups, 0x28);
            resAnimGroupAddress = resAnimGroupOffset == 0 ? v : resAnimGroupOffset + animGroups + 0x28;
        }
        s32 v6 = v;
        nw::anim::ResAnimGroup* resAnimGroup = (nw::anim::ResAnimGroup*)resAnimGroupAddress;
        field<u8>(b24, 0x0) = 1;
        nw::gfx::AnimGroup* animGroup = (nw::gfx::AnimGroup*)vcall<s32>(allocator, 0x8, 0x68, 4);
        if (animGroup) {
            new (animGroup) nw::gfx::AnimGroup(resAnimGroup, this, allocator);
            animGroup2 = animGroup;
            s32 initializeResult = animGroup->initialize(field<s8>(b24, 0x0));
            if ((initializeResult >> 0x1F) + 1 != 0) goto L38;
            if (animGroup2) {
                vcall<void>(animGroup2, 0x0);
                nw::os::IAllocator* allocator2 = animGroup2->mAllocator;
                vcall<void>(allocator2, 0xC, (s32)animGroup2);
            }
        }
        animGroup2 = (nw::gfx::AnimGroup*)v6;
    L38:;
        if (!animGroup2) result = (s32)(s32)0x80000000;
        if ((result & (s32)0x80000000) >= 0) {
            mAnimGroup = animGroup2;
            s32 memberNum = animGroup2->mResAnimGroup->mMemberNum;
            for (i = 0; i < memberNum; i++) {
                nw::anim::ResAnimGroup* resAnimGroup2 = mAnimGroup->mResAnimGroup;
                s32 membersOffset = resAnimGroup2->mMembersOffset;
                s32 members = (s32)(membersOffset == 0 ? (u8*)(void*)v6 : (u8*)resAnimGroup2 + membersOffset + 0x14);
                if (members == 0) {
                    member = 0;
                } else {
                    s32 memberEntry = members + (i << 4);
                    s32 memberOffset = field<s32>(memberEntry, 0x28);
                    member = memberOffset == 0 ? v6 : memberOffset + memberEntry + 0x28;
                }
                s32 targetObjectType = field<s32>(member, 0x10);
                if (targetObjectType == 9) {
                    targetObject = this;
                } else if (targetObjectType == 0xA) {
                    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
                    targetObject = (nw::gfx::Camera*)vcall<s32>(viewUpdater, 0x10);
                } else if (targetObjectType != 0xB) {
                    targetObject = NULL;
                } else {
                    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
                    targetObject = (nw::gfx::Camera*)vcall<s32>(projectionUpdater, 0x10);
                }
                mAnimGroup->mTargetObjectsBegin[i] = targetObject;
                if (field<s32>(member, 0x10) != 9 || field<s32>(member, 0x14) != 0) {
                    mAnimGroup->mTargetsBegin[i] = (u8*)targetObject + field<s32>(member, 0x8);
                } else {
                    mAnimGroup->mTargetsBegin[i] = &mLocalTransform;
                }
                s32 updaterAddress = v6;
                sead::Vector3f* originalValue = NULL;
                mAnimGroup->mTargetIndicesBegin[i] = v6;
                s32 targetObjectType2 = field<s32>(member, 0x10);
                if (targetObjectType2 == 9) {
                    if (field<s32>(member, 0x14) == 0) originalValue = &mOriginalScale;
                } else {
                    if (targetObjectType2 == 0xA) {
                        nw::gfx::ResCamera* originalResource = mOriginalResource;
                        viewUpdaterOffset = originalResource->mViewUpdaterOffset;
                        updaterOffsetRef = &originalResource->mViewUpdaterOffset;
                        if (viewUpdaterOffset == 0) goto L90;
                    } else {
                        if (targetObjectType2 != 0xB) goto L92;
                        nw::gfx::ResCamera* originalResource2 = mOriginalResource;
                        viewUpdaterOffset = originalResource2->mProjectionUpdaterOffset;
                        updaterOffsetRef = &originalResource2->mProjectionUpdaterOffset;
                        if (viewUpdaterOffset == 0) goto L90;
                    }
                    updaterAddress = (s32)((u8*)updaterOffsetRef + viewUpdaterOffset);
                L90:;
                    originalValue = (sead::Vector3f*)(updaterAddress + field<s32>(member, 0x8));
                }
            L92:;
                mAnimGroup->mOriginalValues[i] = originalValue;
            }
            *mAnimBinding->mAnimGroupsBegin = mAnimGroup;
            return result;
        }
        v = result;
    }
    return v;
}

// Frees a camera resource that createOriginalValue cloned, with its two updaters.
void nw::gfx::destroyClonedCamera(nw::os::IAllocator* allocator, nw::gfx::ResCamera* camera)
{
    if (!camera) return;
    s32 projectionUpdaterOffset = camera->mProjectionUpdaterOffset;
    s32 projectionUpdater = (s32)(projectionUpdaterOffset == 0 ? NULL : (u8*)camera + projectionUpdaterOffset + 0xC0);
    if (projectionUpdater != 0) {
        s32 v2 = projectionUpdaterOffset;
        if (v2 != 0) projectionUpdaterOffset = (s32)((u8*)camera + projectionUpdaterOffset + 0xC0);
        if (v2 == 0) projectionUpdaterOffset = 0;
        vcall<void>(allocator, 0xC, projectionUpdaterOffset);
        camera->mProjectionUpdaterOffset = 0;
    }
    s32 viewUpdaterOffset = camera->mViewUpdaterOffset;
    s32 viewUpdater = (s32)(viewUpdaterOffset == 0 ? NULL : (u8*)camera + viewUpdaterOffset + 0xBC);
    if (viewUpdater != 0) {
        s32 v6 = viewUpdaterOffset;
        if (v6 != 0) viewUpdaterOffset = (s32)((u8*)camera + viewUpdaterOffset + 0xBC);
        if (v6 == 0) viewUpdaterOffset = 0;
        vcall<void>(allocator, 0xC, viewUpdaterOffset);
        camera->mViewUpdaterOffset = 0;
    }
    vcall<void>(allocator, 0xC, (s32)camera);
}

void nw::gfx::Camera::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup)
{
    s32 b3c[1];
    s32 flagBytes[1];
    s32 totalSize;
    s32 projectionUpdaterType;
    s32 alignment5;
    field<s32>(flagBytes, 0x0) = flags;
    s32 alignment = calculator->mAlignment;
    nw::anim::ResAnimGroup* resAnimGroup = NULL;
    s32 cameraSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x29C;
    calculator->mSize = cameraSize;
    s32 viewUpdaterType = (u8)field<s32>(resource, 0xB4);
    if (viewUpdaterType != 0) {
        if (viewUpdaterType != 1) {
            if (viewUpdaterType != 2) {
                projectionUpdaterType = (u8)field<s32>(resource, 0xB8);
                if (projectionUpdaterType == 0) goto L1F;
            } else {
                s32 alignment2 = calculator->mAlignment;
                calculator->mSize = (cameraSize + alignment2 - 1 & ~(alignment2 - 1)) + 16;
                projectionUpdaterType = (u8)field<s32>(resource, 0xB8);
                if (projectionUpdaterType == 0) goto L1F;
            }
        } else {
            s32 alignment3 = calculator->mAlignment;
            calculator->mSize = (cameraSize + alignment3 - 1 & ~(alignment3 - 1)) + 16;
            projectionUpdaterType = (u8)field<s32>(resource, 0xB8);
            if (projectionUpdaterType == 0) goto L1F;
        }
    } else {
        s32 alignment4 = calculator->mAlignment;
        calculator->mSize = (cameraSize + alignment4 - 1 & ~(alignment4 - 1)) + 16;
        projectionUpdaterType = (u8)field<s32>(resource, 0xB8);
        if (projectionUpdaterType == 0) goto L1F;
    }
    if (projectionUpdaterType != 1 && projectionUpdaterType != 2) goto L27;
L1F:;
    alignment5 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment5) - 1 & ~(alignment5 - 1)) + 32;
L27:;
    nw::gfx::TransformNode::addInitializeMemorySize(calculator, resource, field<s32>(flagBytes, 0x0), maxCallbackNum, maxChildNum, maxAnimObjectNumPerGroup);
    s32 alignment6 = calculator->mAlignment;
    s32 size = (s32)((s32)(calculator->mSize + alignment6) - 1 & ~(alignment6 - 1)) + 0xC8;
    calculator->mSize = size;
    if (viewUpdaterType == 0) {
        s32 alignment7 = calculator->mAlignment;
        size = (size + alignment7 - 1 & ~(alignment7 - 1)) + 0x18;
    } else {
        if (viewUpdaterType != 1) {
            if (viewUpdaterType != 2) goto L47;
            s32 alignment9 = calculator->mAlignment;
            size = (size + alignment9 - 1 & ~(alignment9 - 1)) + 0x14;
            calculator->mSize = size;
            goto L47;
        }
        s32 alignment8 = calculator->mAlignment;
        size = (size + alignment8 - 1 & ~(alignment8 - 1)) + 32;
    }
    calculator->mSize = size;
L47:;
    if (projectionUpdaterType == 0) {
        s32 alignment10 = calculator->mAlignment;
        totalSize = (size + alignment10 - 1 & ~(alignment10 - 1)) + 0x14;
    } else {
        if (projectionUpdaterType != 1) {
            if (projectionUpdaterType != 2) goto L55;
            s32 alignment12 = calculator->mAlignment;
            calculator->mSize = (size + alignment12 - 1 & ~(alignment12 - 1)) + 0x1C;
            goto L55;
        }
        s32 alignment11 = calculator->mAlignment;
        totalSize = (size + alignment11 - 1 & ~(alignment11 - 1)) + 0x1C;
    }
    calculator->mSize = totalSize;
L55:;
    nw::os::MemorySizeCalculator* animGroupNum = (nw::os::MemorySizeCalculator*)field<u8>(flagBytes, 0x1);
    if (animGroupNum) {
        animGroupNum = (nw::os::MemorySizeCalculator*)resource->mAnimGroupNum;
        if ((s32)animGroupNum > 0) {
            field<u8>(b3c, 0x0) = (s32)resAnimGroup;
            s32 animGroupsOffset = resource->mAnimGroupsOffset;
            nw::anim::ResAnimGroup* resAnimGroup2 = animGroupsOffset == 0 ? resAnimGroup : (nw::anim::ResAnimGroup*)((u8*)resource + animGroupsOffset + 0x2C);
            if (!resAnimGroup2) {
                resAnimGroup = NULL;
            } else {
                s32 resAnimGroupOffset = field<s32>(resAnimGroup2, 0x28);
                if (resAnimGroupOffset != 0) resAnimGroup = (nw::anim::ResAnimGroup*)((u8*)resAnimGroup2 + resAnimGroupOffset + 0x28);
            }
            field<u8>(b3c, 0x0) = 1;
            s32 alignment13 = calculator->mAlignment;
            calculator->mSize = (s32)((s32)(calculator->mSize + alignment13) - 1 & ~(alignment13 - 1)) + 0x68;
            animGroupNum = calculator;
            nw::gfx::AnimGroup::addInitializeMemorySize(animGroupNum, resAnimGroup, field<s8>(b3c, 0x0));
        }
    }
}

bool nw::gfx::Camera::isAnimCompatible(nw::gfx::AnimEvaluator* evaluator)
{
    nw::gfx::AnimEvaluator* animEvaluator2;
    nw::gfx::AnimEvaluator* animEvaluator = evaluator;
    if (animEvaluator) {
        nw::ut::internal::RuntimeTypeInfo* parent = animEvaluator->getRuntimeTypeInfo();
        while (parent != &sAnimBlenderTypeInfo) {
            parent = parent->mParent;
            if (parent) continue;
            animEvaluator2 = NULL;
        L11:;
            if (!animEvaluator2) {
                if (animEvaluator) {
                    nw::ut::internal::RuntimeTypeInfo* parent2 = animEvaluator->getRuntimeTypeInfo();
                    do {
                        if (parent2 == &sAnimEvaluatorTypeInfo) goto L32;
                        parent2 = parent2->mParent;
                    } while (parent2);
                }
                animEvaluator = NULL;
            L32:;
                nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
                nw::anim::ResAnim* resAnim = animEvaluator->mResAnim;
                s32 projectionUpdaterType = field<s32>(resAnim, 0x28);
                if (projectionUpdaterType == vcall<s32>(projectionUpdater, 0x18)) {
                    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
                    s32 viewUpdaterType = field<s32>(resAnim, 0x2C);
                    if (viewUpdaterType == vcall<s32>(viewUpdater, 0x18)) return true;
                }
            } else {
                s32 i = 0;
                s32 animNum = (s32)((u8*)animEvaluator2->mAnimIndicesEnd + -(s32)animEvaluator2->mAnimIndicesBegin) >> 2;
                if (animNum <= 0) return true;
                while (isAnimCompatible((nw::gfx::AnimEvaluator*)animEvaluator2->mAnimIndicesBegin[i])) {
                    i++;
                    if (i >= animNum) return true;
                }
            }
            return false;
        }
        animEvaluator2 = animEvaluator;
        goto L11;
    }
    return true;
}

nw::gfx::Camera* nw::gfx::Camera::create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    s32 isProjectionUpdaterOwner[1];
    s32 isViewUpdaterOwner[1];
    nw::gfx::ProjectionUpdaterHolder projectionUpdaterHolder;
    nw::gfx::ViewUpdaterHolder viewUpdaterHolder;
    nw::gfx::SceneNode* childrenBegin2;
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::ResTransformNode* resTransformNode = resource && (0x4000000A & ~resource->mTypeInfo) == 0 ? resource : NULL;
    s32 memory = vcall<s32>(allocator, 0x8, 0x29C, 4);
    s32 viewUpdaterOffset = field<s32>(resTransformNode, 0xBC);
    s32 viewUpdaterType = (u8)field<s32>(resTransformNode, 0xB4);
    nw::gfx::ResRotateViewUpdater* resViewUpdater = viewUpdaterOffset != 0 ? (nw::gfx::ResRotateViewUpdater*)((u8*)resTransformNode + viewUpdaterOffset + 0xBC) : NULL;
    nw::gfx::RotateViewUpdater* newViewUpdater = NULL;
    if (viewUpdaterType != 0) {
        if (viewUpdaterType != 1) {
            if (viewUpdaterType == 2) newViewUpdater = nw::gfx::RotateViewUpdater::create(allocator, resViewUpdater);
        } else {
            newViewUpdater = (nw::gfx::RotateViewUpdater*)nw::gfx::LookAtTargetViewUpdater::create(allocator, (nw::gfx::ResLookAtTargetViewUpdater*)resViewUpdater);
        }
    } else {
        newViewUpdater = (nw::gfx::RotateViewUpdater*)nw::gfx::AimTargetViewUpdater::create(allocator, (nw::gfx::ResAimTargetViewUpdater*)resViewUpdater);
    }
    nw::gfx::RotateViewUpdater* ownedViewUpdater = newViewUpdater;
    field<u8>(isViewUpdaterOwner, 0x0) = 1;
    s32 projectionUpdaterOffset = field<s32>(resTransformNode, 0xC0);
    s32 projectionUpdaterType = (u8)field<s32>(resTransformNode, 0xB8);
    nw::gfx::ResOrthoProjectionUpdater* resProjectionUpdater = projectionUpdaterOffset != 0 ? (nw::gfx::ResOrthoProjectionUpdater*)((u8*)resTransformNode + projectionUpdaterOffset + 0xC0) : NULL;
    nw::gfx::OrthoProjectionUpdater* newProjectionUpdater = NULL;
    if (projectionUpdaterType != 0) {
        if (projectionUpdaterType != 1) {
            if (projectionUpdaterType == 2) newProjectionUpdater = nw::gfx::OrthoProjectionUpdater::create(allocator, resProjectionUpdater);
        } else {
            newProjectionUpdater = (nw::gfx::OrthoProjectionUpdater*)nw::gfx::FrustumProjectionUpdater::create(allocator, (nw::gfx::ResFrustumProjectionUpdater*)resProjectionUpdater);
        }
    } else {
        newProjectionUpdater = (nw::gfx::OrthoProjectionUpdater*)nw::gfx::PerspectiveProjectionUpdater::create(allocator, (nw::gfx::ResPerspectiveProjectionUpdater*)resProjectionUpdater);
    }
    s32 isProjectionHolderUsed = 0;
    nw::gfx::OrthoProjectionUpdater* ownedProjectionUpdater = newProjectionUpdater;
    nw::gfx::Camera* newCamera = (nw::gfx::Camera*)memory;
    s32 isViewHolderUsed = isProjectionHolderUsed;
    field<u8>(isProjectionUpdaterOwner, 0x0) = 1;
    if (newCamera) {
        f32 wScale = field<f32>(resTransformNode, 0xC4);
        projectionUpdaterHolder.mIsOwner = true;
        projectionUpdaterHolder.mProjectionUpdater = (nw::gfx::ProjectionUpdater*)ownedProjectionUpdater;
        viewUpdaterHolder.mViewUpdater = (nw::gfx::ViewUpdater*)ownedViewUpdater;
        ownedProjectionUpdater = NULL;
        isProjectionHolderUsed = 1;
        viewUpdaterHolder.mIsOwner = field<u8>(isViewUpdaterOwner, 0x0);
        ownedViewUpdater = NULL;
        isViewHolderUsed = isProjectionHolderUsed;
        new (newCamera) nw::gfx::Camera(allocator, resTransformNode, description, wScale, &viewUpdaterHolder, &projectionUpdaterHolder, false);
    }
    nw::gfx::Camera* camera = newCamera;
    if (isViewHolderUsed != 0) {
        nw::gfx::ViewUpdater* viewUpdater = viewUpdaterHolder.mViewUpdater;
        if (viewUpdater && viewUpdaterHolder.mIsOwner) {
            vcall<void>(viewUpdater, 0x0);
            nw::os::IAllocator* allocator2 = viewUpdater->mAllocator;
            vcall<void>(allocator2, 0xC, (s32)viewUpdater);
        }
    }
    if (isProjectionHolderUsed != 0) {
        nw::gfx::ProjectionUpdater* projectionUpdater = projectionUpdaterHolder.mProjectionUpdater;
        if (projectionUpdater && projectionUpdaterHolder.mIsOwner) {
            vcall<void>(projectionUpdater, 0x0);
            nw::os::IAllocator* allocator3 = projectionUpdater->mAllocator;
            vcall<void>(allocator3, 0xC, (s32)projectionUpdater);
        }
    }
    camera->initialize(allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || (parent2 != camera && !parent2->isDescendantOf(camera))) && !camera->mParent) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 isReserved = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    isReserved = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 newMemory = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildren = newMemory;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 dest = newChildren;
                        do {
                            s32 v33 = dest;
                            if (v33 != 0) childrenBegin2 = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (v33 != 0) field<s32>(dest, 0x0) = (s32)childrenBegin2;
                            dest += 4;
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
                    isReserved = 1;
                } else {
                    isReserved = 0;
                }
                if (isReserved == 0) goto LDD;
            }
            childrenEnd2 = parent->mChildrenEnd;
            if (childrenEnd2) *childrenEnd2 = camera;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        LDD:;
            if (isReserved != 0) camera->mParent = parent->mChildrenOwner;
        }
    }
    if (ownedProjectionUpdater && field<u8>(isProjectionUpdaterOwner, 0x0) != 0) {
        vcall<void>(ownedProjectionUpdater, 0x0);
        nw::os::IAllocator* allocator4 = ownedProjectionUpdater->mAllocator;
        vcall<void>(allocator4, 0xC, (s32)ownedProjectionUpdater);
    }
    if (ownedViewUpdater && field<u8>(isViewUpdaterOwner, 0x0) != 0) {
        vcall<void>(ownedViewUpdater, 0x0);
        nw::os::IAllocator* allocator5 = ownedViewUpdater->mAllocator;
        vcall<void>(allocator5, 0xC, (s32)ownedViewUpdater);
    }
    return camera;
}

nw::gfx::Camera::Camera(nw::os::IAllocator* allocator, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, f32 wScale, nw::gfx::ViewUpdaterHolder* viewUpdater, nw::gfx::ProjectionUpdaterHolder* projectionUpdater, bool isResourceOwner)
    : nw::gfx::TransformNode(allocator, resource, description)
{
    nn::math::MTX34Copy(&mViewMatrix, nn::math::MTX34Identity());
    nn::math::MTX34Copy(&mInverseViewMatrix, nn::math::MTX34Identity());
    nn::math::MTX44Copy(&mProjectionMatrix, nn::math::MTX44Identity());
    nn::math::MTX44Copy(&mInverseProjectionMatrix, nn::math::MTX44Identity());
    nn::math::MTX34Copy(&mTextureProjectionMatrix, nn::math::MTX34Identity());
    mViewUpdater = viewUpdater->mViewUpdater;
    mIsViewUpdaterOwner = viewUpdater->mIsOwner;
    viewUpdater->mViewUpdater = NULL;
    mProjectionUpdater = projectionUpdater->mProjectionUpdater;
    mIsProjectionUpdaterOwner = projectionUpdater->mIsOwner;
    projectionUpdater->mProjectionUpdater = NULL;
    mAnimGroup = NULL;
    mOriginalResource = NULL;
    mWScale = wScale;
    mIsResourceOwner = isResourceOwner;
}

nw::gfx::Camera::~Camera()
{
    nw::gfx::ResTransformNode* resource = mResource;
    nw::gfx::ResTransformNode* resTransformNode = resource;
    if (!resTransformNode || (0x4000000A & ~resource->mTypeInfo) != 0) resource = NULL;
    nw::gfx::ResTransformNode* resTransformNode2 = resource;
    if (mIsResourceOwner && resTransformNode2) {
        nw::os::IAllocator* allocator = mAllocator;
        vcall<void>(allocator, 0xC, (s32)resTransformNode2);
    }
    nw::gfx::destroyClonedCamera(mAllocator, mOriginalResource);
    mOriginalResource = NULL;
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    if (animGroup) {
        vcall<void>(animGroup, 0x0);
        nw::os::IAllocator* allocator2 = animGroup->mAllocator;
        vcall<void>(allocator2, 0xC, (s32)animGroup);
        mAnimGroup = NULL;
    }
    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
    if (projectionUpdater && mIsProjectionUpdaterOwner) {
        vcall<void>(projectionUpdater, 0x0);
        nw::os::IAllocator* allocator3 = projectionUpdater->mAllocator;
        vcall<void>(allocator3, 0xC, (s32)projectionUpdater);
    }
    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
    if (viewUpdater && mIsViewUpdaterOwner) {
        vcall<void>(viewUpdater, 0x0);
        nw::os::IAllocator* allocator4 = viewUpdater->mAllocator;
        vcall<void>(allocator4, 0xC, (s32)viewUpdater);
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::Camera::getRuntimeTypeInfo()
{
    return &sCameraTypeInfo;
}
