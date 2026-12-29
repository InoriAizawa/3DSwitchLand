#include "Library/Nw/SceneBuilder.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AmbientLight.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/Fog.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/HemiSphereLight.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ModelDescription.hpp"
#include "Library/Nw/ParticleEmitter.hpp"
#include "Library/Nw/ParticleEmitterCreate.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResHemiSphereLight.hpp"
#include "Library/Nw/ResParticleModel.hpp"
#include "Library/Nw/ResSceneEnvironmentSetting.hpp"
#include "Library/Nw/ResSkeletalModel.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneEnvironmentSetting.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/SkeletalModelDescription.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Nw/VertexLight.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Makes a node for one resource by its type number, and its children if asked to. With isSizeOnly it only adds up the memory for them.
nw::gfx::SceneNode* nw::gfx::SceneBuilder::createNode(nw::os::MemorySizeCalculator* calculator, nw::os::MemorySizeCalculator* deviceCalculator, nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, bool isRecursive, bool isSizeOnly)
{
    s32 b4054[4];
    s32 description5[4];
    s32 b3054[4];
    s32 description4[4];
    s32 b2050[1];
    s32 description3[4];
    s32 b1054[4];
    s32 description2[4];
    s32 b64[1];
    s32 b50[3];
    nw::gfx::SkeletalModelDescription description;
    s32 v36;
    nw::gfx::SceneNode* sceneNode;
    s32 v15;
    nw::anim::ResAnimGroup* resAnimGroup;
    nw::gfx::SceneEnvironmentSetting* parentNode;
    if (!resource) return NULL;
    s32 typeInfo = resource->mTypeInfo;
    nw::gfx::SceneEnvironmentSetting* object = NULL;
    if (typeInfo != 0x40000042) {
        if (typeInfo > 0x40000042) {
            if (typeInfo + (s32)(s32)0xBFFFFFBE == 0xE0) {
                field<u8>(&description, 0x10) = 1;
                field<u8>(&description, 0x11) = 1;
                description.mSharedMaterialModel = (nw::gfx::Model*)4;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
                field<u8>(&description, 0x10) = mIsFixedSizeMemory;
                description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
                field<u8>(&description, 0x11) = mIsAnimationEnabled;
                if (!isSizeOnly) {
                    sceneNode = (nw::gfx::SceneNode*)nw::gfx::HemiSphereLight::create(parent, (nw::gfx::ResHemiSphereLight*)resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                    goto L377;
                }
                if (calculator) nw::gfx::HemiSphereLight::getMemorySize(calculator, (nw::gfx::ResHemiSphereLight*)resource, description.mBufferOption, (s32)description.mSharedMaterialModel, (s32)description.mSharedMeshNodeVisibilityModel, (s32)description.mSharedSkeleton);
                if (!deviceCalculator) goto L26B;
                goto L4A;
            }
            if (typeInfo + (s32)(s32)0xBFFFFFBE > 0xE0) {
                if (typeInfo + (s32)(s32)0xBFFFFFBE == 0x1E0) {
                    field<u8>(&description, 0x10) = 1;
                    field<u8>(&description, 0x11) = 1;
                    description.mSharedMaterialModel = (nw::gfx::Model*)4;
                    description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
                    description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
                    field<u8>(&description, 0x10) = mIsFixedSizeMemory;
                    description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
                    description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
                    description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
                    field<u8>(&description, 0x11) = mIsAnimationEnabled;
                    if (!isSizeOnly) {
                        sceneNode = (nw::gfx::SceneNode*)nw::gfx::VertexLight::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                        goto L377;
                    }
                    if (calculator) nw::gfx::VertexLight::getMemorySize(calculator, resource, description.mBufferOption, (s32)description.mSharedMaterialModel, (s32)description.mSharedMeshNodeVisibilityModel, (s32)description.mSharedSkeleton);
                    if (!deviceCalculator) goto L26B;
                    goto L4A;
                }
                if (typeInfo + (s32)(s32)0xBFFFFFBE != 0x3E0) goto L269;
                field<u8>(&description, 0x10) = 1;
                field<u8>(&description, 0x11) = 1;
                description.mSharedMaterialModel = (nw::gfx::Model*)4;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
                field<u8>(&description, 0x10) = mIsFixedSizeMemory;
                description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
                field<u8>(&description, 0x11) = mIsAnimationEnabled;
                if (!isSizeOnly) {
                    sceneNode = (nw::gfx::SceneNode*)nw::gfx::AmbientLight::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                    goto L377;
                }
                if (calculator) nw::gfx::AmbientLight::getMemorySize(calculator, resource, description.mBufferOption, (s32)description.mSharedMaterialModel, (s32)description.mSharedMeshNodeVisibilityModel, (s32)description.mSharedSkeleton);
                if (!deviceCalculator) goto L26B;
            } else {
                if (typeInfo + (s32)(s32)0xBFFFFFBE == 0x50) {
                    description.mIsFixedSizeMemory = true;
                    description.mIsAnimationEnabled = true;
                    description.mMaxAnimObjectNumPerGroup = 1;
                    description.mMaxCallbackNum = 4;
                    description.mMaxChildNum = 8;
                    description.mBufferOption = cMaterialBufferOption_None;
                    description.mSharedMaterialModel = NULL;
                    description.mSharedMeshNodeVisibilityModel = NULL;
                    description.mSharedSkeleton = NULL;
                    description.mIsFixedSizeMemory = mIsFixedSizeMemory;
                    description.mMaxCallbackNum = mMaxCallbackNum;
                    description.mMaxChildNum = mMaxChildNum;
                    description.mBufferOption = mBufferOption;
                    description.mSharedMaterialModel = mSharedMaterialModel;
                    description.mSharedMeshNodeVisibilityModel = mSharedMeshNodeVisibilityModel;
                    description.mMaxAnimObjectNumPerGroup = mMaxAnimObjectNumPerGroup;
                    description.mIsAnimationEnabled = mIsAnimationEnabled;
                    if (!isSizeOnly) {
                        sceneNode = (nw::gfx::SceneNode*)nw::gfx::SkeletalModel::create(description, parent, (nw::gfx::ResSkeletalModel*)resource, allocator);
                        goto L377;
                    }
                    if (!calculator) goto L269;
                    s32 v6 = field<s32>(resource, 0xE0);
                    s32 resSkeleton = (s32)(v6 != 0 ? (u8*)resource + v6 + 0xE0 : (u8*)(void*)v6);
                    s32 v8 = field<s32>(resSkeleton, 0x18) << 6;
                    s32 alignment = calculator->mAlignment;
                    calculator->mAlignment = 32;
                    s32 maxAlignment = calculator->mMaxAlignment;
                    if ((u32)maxAlignment < 32) maxAlignment = 32;
                    calculator->mMaxAlignment = maxAlignment;
                    u32 size = calculator->mSize;
                    calculator->mAlignment = alignment;
                    calculator->mSize = ((s32)size + 0x1F & ~0x1F) + v8;
                    s32 maxAlignment2 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment2 >= (u32)alignment) alignment = maxAlignment2;
                    calculator->mMaxAlignment = alignment;
                    s32 alignment2 = calculator->mAlignment;
                    s32 maxCallbackNum = description.mMaxCallbackNum;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 0x60;
                    s32 v9 = field<s32>(resSkeleton, 0x18) << 6;
                    s32 alignment3 = calculator->mAlignment;
                    calculator->mAlignment = 32;
                    s32 maxAlignment3 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment3 < 32) maxAlignment3 = 32;
                    calculator->mMaxAlignment = maxAlignment3;
                    calculator->mSize = ((s32)calculator->mSize + 0x1F & ~0x1F) + v9;
                    calculator->mAlignment = alignment3;
                    s32 maxAlignment4 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment4 < (u32)alignment3) maxAlignment4 = alignment3;
                    calculator->mMaxAlignment = maxAlignment4;
                    s32 v10 = field<s32>(resSkeleton, 0x18);
                    s32 alignment4 = calculator->mAlignment;
                    calculator->mAlignment = 32;
                    s32 maxAlignment5 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment5 < 32) maxAlignment5 = 32;
                    calculator->mMaxAlignment = maxAlignment5;
                    calculator->mSize = ((s32)calculator->mSize + 0x1F & ~0x1F) + v10 * 0x30;
                    calculator->mAlignment = alignment4;
                    s32 maxAlignment6 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment6 < (u32)alignment4) maxAlignment6 = alignment4;
                    calculator->mMaxAlignment = maxAlignment6;
                    s32 v11 = field<s32>(resSkeleton, 0x18);
                    s32 v12 = 32;
                    s32 alignment5 = calculator->mAlignment;
                    calculator->mAlignment = 32;
                    s32 maxAlignment7 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment7 >= 32) v12 = maxAlignment7;
                    calculator->mMaxAlignment = v12;
                    u32 size2 = calculator->mSize;
                    calculator->mAlignment = alignment5;
                    calculator->mSize = ((s32)size2 + 0x1F & ~0x1F) + v11 * 0x30;
                    s32 maxAlignment8 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment8 >= (u32)alignment5) alignment5 = maxAlignment8;
                    calculator->mMaxAlignment = alignment5;
                    s32 alignment6 = calculator->mAlignment;
                    s32 v13 = (s32)((s32)(calculator->mSize + alignment6) - 1 & ~(alignment2 - 1)) + 0x14;
                    calculator->mSize = v13;
                    if (maxCallbackNum != 0) {
                        s32 alignment7 = calculator->mAlignment;
                        s32 v14 = ((v13 + alignment7 - 1 & ~(alignment2 - 1)) + (maxCallbackNum << 2) + alignment7 - 1 & ~(alignment2 - 1)) + 0x14;
                        calculator->mSize = v14;
                        v15 = (v14 + alignment7 - 1 & ~(alignment2 - 1)) + (maxCallbackNum << 2);
                    } else {
                        v15 = (v13 + alignment6 - 1 & ~(alignment2 - 1)) + 0x14;
                    }
                    calculator->mSize = v15;
                    calculator->mSize = (s32)((s32)(calculator->mSize + calculator->mAlignment) - 1 & ~(alignment2 - 1)) + 0x234;
                    s32 maxCallbackNum2 = description.mMaxCallbackNum;
                    s32 maxChildNum = description.mMaxChildNum;
                    s32 maxAnimObjectNumPerGroup = description.mMaxAnimObjectNumPerGroup;
                    MaterialBufferOption bufferOption = description.mBufferOption;
                    field<s32>(b64, 0x0) = field<s32>(&description, 0x0);
                    copy<3>(b50, &description.mSharedMaterialModel);
                    nw::gfx::Model::addInitializeMemorySize(calculator, (nw::gfx::ResModel*)resource, field<s32>(b64, 0x0), maxCallbackNum2, maxChildNum, maxAnimObjectNumPerGroup, bufferOption, (nw::gfx::Model*)field<s32>(b50, 0x0), (nw::gfx::Model*)field<s32>(b50, 0x4));
                    if (field<u8>(b64, 0x1) == 0) goto L269;
                    s32 animGroupNum = resource->mAnimGroupNum;
                    s32 i = 0;
                    if (animGroupNum <= 0) goto L269;
                    s32 animGroupsOffset = resource->mAnimGroupsOffset;
                    for (;;) {
                        resAnimGroup = animGroupsOffset == 0 ? NULL : (nw::anim::ResAnimGroup*)((u8*)resource + animGroupsOffset + 0x2C);
                        if (resAnimGroup) {
                            s32 animGroupEntry = (s32)((u8*)resAnimGroup + i * 16);
                            s32 animGroupOffset = field<s32>(animGroupEntry, 0x28);
                            resAnimGroup = animGroupOffset == 0 ? NULL : (nw::anim::ResAnimGroup*)(animGroupEntry + animGroupOffset + 0x28);
                        }
                        if ((s32)(resAnimGroup->mFlags & 1) != 0 && resAnimGroup->mType == 1) break;
                        i++;
                        if (i >= animGroupNum) goto L269;
                    }
                    s32 alignment8 = calculator->mAlignment;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment8) - 1 & ~(alignment8 - 1)) + 0x68;
                    nw::gfx::AnimGroup::addInitializeMemorySize(calculator, resAnimGroup, true);
                    goto L269;
                }
                if (typeInfo + (s32)(s32)0xBFFFFFBE != 0x60) {
                    if (typeInfo + (s32)(s32)0xBFFFFFBE != 0xD0) goto L269;
                    s32 typeInfo2 = resource->mTypeInfo;
                    description.mIsFixedSizeMemory = true;
                    description.mIsAnimationEnabled = true;
                    description.mMaxCallbackNum = 4;
                    description.mMaxChildNum = 8;
                    description.mBufferOption = cMaterialBufferOption_None;
                    description.mMaxAnimObjectNumPerGroup = 1;
                    description.mSharedMaterialModel = NULL;
                    description.mSharedMeshNodeVisibilityModel = NULL;
                    description.mSharedSkeleton = NULL;
                    nw::gfx::ResTransformNode* resTransformNode = (0x40000112 & ~typeInfo2) == 0 ? resource : NULL;
                    description.mIsFixedSizeMemory = mIsFixedSizeMemory;
                    description.mMaxCallbackNum = mMaxCallbackNum;
                    description.mBufferOption = mBufferOption;
                    description.mSharedMaterialModel = mSharedMaterialModel;
                    description.mSharedMeshNodeVisibilityModel = mSharedMeshNodeVisibilityModel;
                    description.mMaxChildNum = resTransformNode->mChildNum + field<s32>(resTransformNode, 0xE0) + mAdditionalParticleSetNum;
                    description.mSharedSkeleton = (nw::gfx::Skeleton*)(field<s32>(resTransformNode, 0xE0) + mAdditionalParticleSetNum);
                    description.mIsAnimationEnabled = mIsAnimationEnabled;
                    if (!isSizeOnly) {
                        sceneNode = (nw::gfx::SceneNode*)nw::gfx::ParticleModel::create(parent, (nw::gfx::ResParticleModel*)resource, (nw::gfx::ParticleModelDescription*)&description, allocator, deviceAllocator);
                        goto L377;
                    }
                    if (calculator) nw::gfx::ParticleModel::getMemorySize(calculator, (nw::gfx::ResParticleModel*)resTransformNode, (nw::gfx::ParticleModelDescription*)&description);
                    if (!deviceCalculator) goto L26B;
                    nw::gfx::ParticleModel::getDeviceMemorySize(deviceCalculator, (nw::gfx::ResParticleModel*)resTransformNode);
                    goto L26B;
                }
                field<u8>(&description, 0x10) = 1;
                field<u8>(&description, 0x11) = 1;
                description.mSharedMaterialModel = (nw::gfx::Model*)4;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
                field<u8>(&description, 0x10) = mIsFixedSizeMemory;
                description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
                field<u8>(&description, 0x11) = mIsAnimationEnabled;
                if (!isSizeOnly) {
                    sceneNode = (nw::gfx::SceneNode*)nw::gfx::FragmentLight::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                    goto L377;
                }
                if (calculator) nw::gfx::FragmentLight::getMemorySize(calculator, resource, description.mBufferOption, (s32)description.mSharedMaterialModel, (s32)description.mSharedMeshNodeVisibilityModel, (s32)description.mSharedSkeleton);
                if (!deviceCalculator) goto L26B;
            }
        } else if (typeInfo == 0x40000006) {
            field<u8>(&description, 0x10) = 1;
            field<u8>(&description, 0x11) = 1;
            description.mSharedMaterialModel = (nw::gfx::Model*)4;
            description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
            description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
            field<u8>(&description, 0x10) = mIsFixedSizeMemory;
            description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
            description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
            field<u8>(&description, 0x11) = mIsAnimationEnabled;
            if (!isSizeOnly) {
                sceneNode = (nw::gfx::SceneNode*)nw::gfx::ParticleEmitter::create(parent, (nw::gfx::ResParticleEmitter*)resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                goto L377;
            }
            if (calculator) nw::gfx::ParticleEmitter::getMemorySize(calculator, (nw::gfx::ResParticleEmitter*)resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption);
            if (!deviceCalculator) goto L26B;
        } else {
            if (typeInfo <= 0x40000006) {
                if (typeInfo == 0x800000) {
                    if (!isSizeOnly) {
                        object = nw::gfx::SceneEnvironmentSetting::create((nw::gfx::ResSceneEnvironmentSetting*)resource, (s32)&description.mSharedSkeleton, allocator);
                        goto L387;
                    }
                    if (!calculator) goto L26B;
                    nw::gfx::SceneEnvironmentSetting::getMemorySize(calculator, (nw::gfx::ResSceneEnvironmentSetting*)resource);
                    goto L26B;
                }
                if (typeInfo != 0x40000000) {
                    if (typeInfo != 0x40000002) goto L269;
                    field<u8>(&description, 0x10) = 1;
                    field<u8>(&description, 0x11) = 1;
                    description.mSharedMaterialModel = (nw::gfx::Model*)4;
                    description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
                    description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
                    field<u8>(&description, 0x10) = mIsFixedSizeMemory;
                    description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
                    description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
                    description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
                    field<u8>(&description, 0x11) = mIsAnimationEnabled;
                    if (!isSizeOnly) {
                        sceneNode = (nw::gfx::SceneNode*)nw::gfx::TransformNode::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                        goto L377;
                    }
                    if (calculator) {
                        nw::gfx::Model* sharedMaterialModel2 = description.mSharedMaterialModel;
                        nw::gfx::Model* sharedMeshNodeVisibilityModel2 = description.mSharedMeshNodeVisibilityModel;
                        nw::gfx::Skeleton* sharedSkeleton2 = description.mSharedSkeleton;
                        field<s32>(description5, 0x0) = description.mBufferOption;
                        s32 alignment17 = calculator->mAlignment;
                        calculator->mSize = (s32)((s32)(calculator->mSize + alignment17) - 1 & ~(alignment17 - 1)) + 0x148;
                        nw::gfx::TransformNode::addInitializeMemorySize(calculator, resource, field<s32>(description5, 0x0), (s32)sharedMaterialModel2, (s32)sharedMeshNodeVisibilityModel2, (s32)sharedSkeleton2);
                    }
                    if (!deviceCalculator) goto L26B;
                    goto L4A;
                }
                field<u8>(&description, 0x10) = 1;
                field<u8>(&description, 0x11) = 1;
                description.mSharedMaterialModel = (nw::gfx::Model*)4;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
                field<u8>(&description, 0x10) = mIsFixedSizeMemory;
                description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
                description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
                field<u8>(&description, 0x11) = mIsAnimationEnabled;
                if (!isSizeOnly) {
                    sceneNode = nw::gfx::SceneNode::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                    goto L377;
                }
                if (calculator) {
                    copy<4>(description3, &description.mBufferOption);
                    s32 alignment10 = calculator->mAlignment;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment10) - 1 & ~(alignment10 - 1)) + 0x4C;
                    copy<4>(b3054, description3);
                    s32 v33 = field<s32>(b3054, 0x8) << 2;
                    s32 alignment11 = calculator->mAlignment;
                    calculator->mAlignment = 32;
                    s32 maxAlignment9 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment9 < 32) maxAlignment9 = 32;
                    calculator->mMaxAlignment = maxAlignment9;
                    u32 size3 = calculator->mSize;
                    calculator->mAlignment = alignment11;
                    calculator->mSize = v33 + ((s32)size3 + 0x1F & ~0x1F);
                    s32 maxAlignment10 = calculator->mMaxAlignment;
                    if ((u32)maxAlignment10 >= (u32)alignment11) alignment11 = maxAlignment10;
                    calculator->mMaxAlignment = alignment11;
                    s32 v34 = field<s32>(b3054, 0x4);
                    if (v34 != 0) {
                        s32 alignment12 = calculator->mAlignment;
                        s32 v35 = (s32)((s32)(calculator->mSize + alignment12) - 1 & ~(alignment12 - 1)) + 0x14;
                        calculator->mSize = v35;
                        v36 = (v35 + calculator->mAlignment - 1 & ~(alignment12 - 1)) + (v34 << 2);
                    } else {
                        s32 alignment13 = calculator->mAlignment;
                        v36 = (s32)((s32)(calculator->mSize + alignment13) - 1 & ~(alignment13 - 1)) + 0x14;
                    }
                    calculator->mSize = v36;
                    if (field<u8>(b3054, 0x1) != 0) {
                        s32 animGroupNum2 = resource->mAnimGroupNum;
                        if (animGroupNum2 != 0) {
                            s32 alignment14 = calculator->mAlignment;
                            s32 alignment15 = calculator->mAlignment;
                            s32 alignment16 = calculator->mAlignment;
                            calculator->mSize = ((s32)(((s32)(((s32)(calculator->mSize + alignment14) - 1 & ~(alignment14 - 1)) + alignment15) + 0x2B & ~(alignment15 - 1)) + (animGroupNum2 << 2) + alignment16) - 1 & ~(alignment16 - 1)) + (animGroupNum2 * field<s32>(b3054, 0xC) << 2);
                        }
                    }
                }
                if (!deviceCalculator) goto L26B;
                copy<4>(description4, &description.mBufferOption);
                goto L26B;
            }
            if (typeInfo != 0x4000000A) {
                if (typeInfo != 0x40000012) goto L269;
                field<u8>(&description, 0x4) = 1;
                field<u8>(&description, 0x5) = 1;
                description.mMaxChildNum = 4;
                description.mSharedMaterialModel = NULL;
                description.mMaxAnimObjectNumPerGroup = 8;
                description.mBufferOption = cMaterialBufferOption_ShaderParameter;
                description.mSharedMeshNodeVisibilityModel = NULL;
                description.mSharedSkeleton = NULL;
                field<u8>(&description, 0x4) = mIsFixedSizeMemory;
                description.mMaxChildNum = mMaxCallbackNum;
                description.mMaxAnimObjectNumPerGroup = mMaxChildNum;
                description.mSharedMaterialModel = (nw::gfx::Model*)mBufferOption;
                description.mSharedMeshNodeVisibilityModel = mSharedMaterialModel;
                description.mSharedSkeleton = (nw::gfx::Skeleton*)mSharedMeshNodeVisibilityModel;
                field<u8>(&description, 0x5) = mIsAnimationEnabled;
                description.mBufferOption = (MaterialBufferOption)mMaxAnimObjectNumPerGroup;
                if (!isSizeOnly) {
                    sceneNode = (nw::gfx::SceneNode*)nw::gfx::Model::create(parent, (nw::gfx::ResModel*)resource, *(nw::gfx::ModelDescription*)&description.mMaxCallbackNum, allocator);
                    goto L377;
                }
                if (calculator) {
                    nw::gfx::Model* sharedMaterialModel = description.mSharedMaterialModel;
                    nw::gfx::Model* sharedMeshNodeVisibilityModel = description.mSharedMeshNodeVisibilityModel;
                    nw::gfx::Skeleton* sharedSkeleton = description.mSharedSkeleton;
                    s32 v26 = description.mMaxCallbackNum;
                    s32 v27 = description.mMaxChildNum;
                    s32 v28 = description.mMaxAnimObjectNumPerGroup;
                    field<s32>(b2050, 0x0) = description.mBufferOption;
                    s32 alignment9 = calculator->mAlignment;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment9) - 1 & ~(alignment9 - 1)) + 0x220;
                    nw::gfx::Model::addInitializeMemorySize(calculator, (nw::gfx::ResModel*)resource, v26, v27, v28, field<s32>(b2050, 0x0), (MaterialBufferOption)(s32)sharedMaterialModel, sharedMeshNodeVisibilityModel, (nw::gfx::Model*)sharedSkeleton);
                }
                if (!deviceCalculator) goto L26B;
                field<u8>(b2050, 0x0) = field<u8>(&description, 0x4);
                field<u8>(b2050, 0x1) = field<u8>(&description, 0x5);
                goto L26B;
            }
            field<u8>(&description, 0x10) = 1;
            field<u8>(&description, 0x11) = 1;
            description.mSharedMaterialModel = (nw::gfx::Model*)4;
            description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
            description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
            field<u8>(&description, 0x10) = mIsFixedSizeMemory;
            description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
            description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
            description.mSharedSkeleton = (nw::gfx::Skeleton*)mMaxAnimObjectNumPerGroup;
            field<u8>(&description, 0x11) = mIsAnimationEnabled;
            if (!isSizeOnly) {
                sceneNode = (nw::gfx::SceneNode*)nw::gfx::Camera::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
                goto L377;
            }
            if (calculator) nw::gfx::Camera::getMemorySize(calculator, resource, description.mBufferOption, (s32)description.mSharedMaterialModel, (s32)description.mSharedMeshNodeVisibilityModel, (s32)description.mSharedSkeleton);
            if (!deviceCalculator) goto L26B;
        }
        field<u8>(description2, 0x0) = field<u8>(&description, 0x10);
        field<u8>(description2, 0x1) = field<u8>(&description, 0x11);
        field<s32>(description2, 0x4) = (s32)description.mSharedMaterialModel;
        field<s32>(description2, 0x8) = (s32)description.mSharedMeshNodeVisibilityModel;
        field<s32>(description2, 0xC) = (s32)description.mSharedSkeleton;
        copy<4>(b1054, description2);
        goto L26B;
    L269:;
        if (!isSizeOnly) goto L387;
        goto L26B;
    }
    field<u8>(&description, 0x10) = 1;
    field<u8>(&description, 0x11) = 1;
    description.mSharedMaterialModel = (nw::gfx::Model*)4;
    description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)8;
    description.mSharedSkeleton = (nw::gfx::Skeleton*)1;
    field<u8>(&description, 0x10) = mIsFixedSizeMemory;
    description.mSharedMaterialModel = (nw::gfx::Model*)mMaxCallbackNum;
    description.mSharedMeshNodeVisibilityModel = (nw::gfx::Model*)mMaxChildNum;
    field<u8>(&description, 0x11) = mIsAnimationEnabled;
    if (isSizeOnly) {
        if (calculator) nw::gfx::Fog::getMemorySize(calculator, resource, description.mBufferOption, (s32)description.mSharedMaterialModel, (s32)description.mSharedMeshNodeVisibilityModel, (s32)description.mSharedSkeleton);
        if (!deviceCalculator) goto L26B;
        goto L4A;
    }
    sceneNode = (nw::gfx::SceneNode*)nw::gfx::Fog::create(parent, resource, *(nw::gfx::SceneNodeDescription*)&description.mBufferOption, allocator);
L377:;
    object = (nw::gfx::SceneEnvironmentSetting*)sceneNode;
L387:;
    if (object) {
        nw::ut::internal::RuntimeTypeInfo* runtimeTypeInfo_ = object->getRuntimeTypeInfo();
        while (runtimeTypeInfo_ != &sSceneNodeTypeInfo) {
            runtimeTypeInfo_ = runtimeTypeInfo_->mParent;
            if (!runtimeTypeInfo_) goto L394;
        }
        parentNode = object;
        goto L395;
    }
L394:;
    parentNode = NULL;
L395:;
    if (!parentNode || !isRecursive) return (nw::gfx::SceneNode*)object;
    createChildren(NULL, NULL, (nw::gfx::TransformNode*)parentNode, resource, allocator, deviceAllocator, false);
    return (nw::gfx::SceneNode*)object;
L4A:;
    field<u8>(description5, 0x0) = field<u8>(&description, 0x10);
    field<u8>(description5, 0x1) = field<u8>(&description, 0x11);
    field<s32>(description5, 0x4) = (s32)description.mSharedMaterialModel;
    field<s32>(description5, 0x8) = (s32)description.mSharedMeshNodeVisibilityModel;
    field<s32>(description5, 0xC) = (s32)description.mSharedSkeleton;
    copy<4>(b4054, description5);
L26B:;
    if (isRecursive) createChildren(calculator, deviceCalculator, NULL, resource, NULL, NULL, true);
    return (nw::gfx::SceneNode*)object;
}
