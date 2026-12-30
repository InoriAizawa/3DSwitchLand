#include "Library/Nw/ResLightingLookupTable.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/AnimObjectType.hpp"
#include "Library/Nw/BufferedMaterialActivator.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/FragmentShaderSetup.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/IMaterialActivator.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/MaterialCleanup.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ModelDescription.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResMeshNodeVisibility.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/ShaderReference.hpp"
#include "Library/Nw/ShadowTexture.hpp"
#include "Library/Nw/TextureMapperTexture.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Nw/UnbufferedMaterialActivator.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern u8 data_003D8348[];
extern u8 data_003D8488[];
extern void* sClonePixelBasedTextureMapperFunc;
extern void* sCloneProceduralTextureMapperFunc;
extern void* sDestroyPixelBasedTextureMapperFunc;
extern void* sDestroyProceduralTextureMapperFunc;

nw::gfx::ResMaterialData* nw::gfx::Material::getPart(MaterialBufferOption part)
{
    if (((u16)part & ~mOwnerModel->mBufferOption) != 0) return mOriginal;
    s32 v = mBufferNum <= 0 ? 0 : 1;
    return v != 0 ? *mBuffersBegin : NULL;
}

nw::gfx::CloneLightingLookupTableResult nw::gfx::cloneLightingLookupTable(nw::gfx::Material* material, nw::os::IAllocator* allocator, nw::gfx::ResLightingLookupTable* table)
{
    nw::gfx::CloneLightingLookupTableResult result;
    s32 clone = vcall<s32>(allocator, 0x8, 0xC, 4);
    if (clone == 0) {
        result.mResult = (s32)(s32)0x80000000;
        result.mTable = NULL;
        return result;
    }
    copy<3>((void*)clone, table);
    s32 cloneTable = vcall<s32>(allocator, 0x8, 16, 4);
    if (cloneTable == 0) {
        vcall<void>(allocator, 0xC, clone);
        result.mResult = (s32)(s32)0x80000000;
        result.mTable = NULL;
        return result;
    }
    s32 tableOffset = table->mTableOffset;
    s32 sourceTable = (s32)(tableOffset == 0 ? NULL : (u8*)table + tableOffset + 0x8);
    copy<4>((void*)cloneTable, (void*)sourceTable);
    s32 v6 = field<s32>(sourceTable, 0xC);
    s32 v7 = v6 == 0 ? 0 : sourceTable + v6 + 0xC;
    field<s32>(cloneTable, 0xC) = v7 != 0 ? v7 - (cloneTable + 0xC) : 0;
    s32 v8 = field<s32>(sourceTable, 0x4);
    s32 v9 = v8 == 0 ? 0 : sourceTable + v8 + 4;
    field<s32>(cloneTable, 0x4) = v9 != 0 ? v9 - (cloneTable + 4) : 0;
    s32 v10 = field<s32>(sourceTable, 0x8);
    s32 v11 = v10 == 0 ? 0 : sourceTable + v10 + 8;
    field<s32>(cloneTable, 0x8) = v11 != 0 ? v11 - (cloneTable + 8) : 0;
    field<s32>(clone, 0x0) = (u8)table->mInput;
    field<s32>(clone, 0x4) = (u8)table->mScale;
    field<s32>(clone, 0x8) = cloneTable - (clone + 8);
    result.mTable = (nw::gfx::ResLightingLookupTable*)clone;
    result.mResult = 0;
    return result;
}

sead::Matrix44f* nn::math::MTX44Identity()
{
    if ((sIdentityMtx44Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx44Guard)) {
        sIdentityMtx44.m[0] = 1.0f;
        sIdentityMtx44.m[1] = 0.0f;
        sIdentityMtx44.m[2] = 0.0f;
        sIdentityMtx44.m[3] = 0.0f;
        sIdentityMtx44.m[4] = 0.0f;
        sIdentityMtx44.m[5] = 1.0f;
        sIdentityMtx44.m[6] = 0.0f;
        sIdentityMtx44.m[7] = 0.0f;
        sIdentityMtx44.m[8] = 0.0f;
        sIdentityMtx44.m[9] = 0.0f;
        sIdentityMtx44.m[10] = 1.0f;
        sIdentityMtx44.m[11] = 0.0f;
        sIdentityMtx44.m[12] = 0.0f;
        sIdentityMtx44.m[13] = 0.0f;
        sIdentityMtx44.m[14] = 0.0f;
        sIdentityMtx44.m[15] = 1.0f;
    }
    return &sIdentityMtx44;
}

void* nw::gfx::Material::getAnimTarget(nw::anim::ResMaterialAnimMember** member, nw::gfx::ResMaterialData* material)
{
    nw::anim::ResMaterialAnimMember* member2;
    s32 objectIndex;
    s32 v;
    s32 v2;
    s32 v3;
    nw::anim::ResMaterialAnimMember* member3;
    s32 objectIndex2;
    s32 v4;
    nw::anim::ResMaterialAnimMember* member4;
    s32 objectIndex3;
    nw::gfx::ResMaterialColor* resMaterialColor = NULL;
    switch ((*member)->mObjectType) {
    case cAnimObjectType_MaterialColor:
        (*member)->mMaterial = material;
        resMaterialColor = &material->mColor;
        break;
    case cAnimObjectType_TextureSampler:
        member2 = *member;
        objectIndex = member2->mObjectIndex;
        member2->mMaterial = material;
        v = (s32)((u8*)material + objectIndex * 4);
        v2 = field<s32>(v, 0x274);
        v3 = v + 0x274;
        if (v2 != 0) return (void*)(v2 + v3);
        break;
    case cAnimObjectType_TextureMapper:
        member3 = *member;
        objectIndex2 = member3->mObjectIndex;
        member3->mMaterial = material;
        v4 = (s32)((u8*)material + objectIndex2 * 4);
        v2 = field<s32>(v4, 0x274);
        v3 = v4 + 0x274;
        if (v2 != 0) return (void*)(v2 + v3);
        break;
    case cAnimObjectType_BlendOperation:
        (*member)->mMaterial = material;
        return (u8*)material + 0x12C;
    case cAnimObjectType_TextureCoordinator:
        member4 = *member;
        objectIndex3 = member4->mObjectIndex;
        member4->mMaterial = material;
        return &material->mTextureCoordinators[objectIndex3];
    case cAnimObjectType_Bone: default:
        return NULL;
    }
    return resMaterialColor;
}

bool nw::gfx::Material::isAnimTargetBuffered(AnimObjectType objectType)
{
    if (mBufferNum > 0) {
        MaterialBufferOption bufferOption = mOwnerModel->mBufferOption;
        switch (objectType) {
        case cAnimObjectType_MaterialColor:
            if (((u16)4 & ~bufferOption) != 0) return false;
            break;
        case cAnimObjectType_TextureSampler:
            if (((u16)32 & ~bufferOption) != 0) return false;
            break;
        case cAnimObjectType_TextureMapper:
            if (((u16)32 & ~bufferOption) != 0) return false;
            break;
        case cAnimObjectType_BlendOperation:
            if (((u16)0x800 & ~bufferOption) != 0) return false;
            break;
        case cAnimObjectType_TextureCoordinator:
            if (((u16)16 & ~bufferOption) != 0) return false;
            break;
        case cAnimObjectType_Bone: default:
            return false;
        }
        return true;
    }
    return false;
}

nw::gfx::BufferedMaterialActivator* nw::gfx::BufferedMaterialActivator::create(nw::os::IAllocator* allocator)
{
    s32 activator = vcall<s32>(allocator, 0x8, 8, 4);
    if (activator != 0) {
        field<s32>(activator, 0x0) = (s32)data_003D8348;
        field<s32>(activator, 0x4) = (s32)allocator;
    }
    return (nw::gfx::BufferedMaterialActivator*)activator;
}

nw::gfx::UnbufferedMaterialActivator* nw::gfx::UnbufferedMaterialActivator::create(nw::os::IAllocator* allocator)
{
    s32 activator = vcall<s32>(allocator, 0x8, 8, 4);
    if (activator != 0) {
        field<s32>(activator, 0x0) = (s32)data_003D8488;
        field<s32>(activator, 0x4) = (s32)allocator;
    }
    return (nw::gfx::UnbufferedMaterialActivator*)activator;
}

nw::gfx::ResTextureMapper* nw::gfx::cloneTextureMapper(nw::gfx::ResTextureMapper** textureMapper, nw::os::IAllocator* allocator)
{
    nw::gfx::ResTextureMapper* textureMapper2 = *textureMapper;
    s32 v = 0;
    u32 typeInfo = textureMapper2->mTypeInfo;
    if ((s32)typeInfo == (s32)(s32)0x80000000) {
        v = ((s32 (*)(s32, s32, s32))sClonePixelBasedTextureMapperFunc)((s32)textureMapper2, (s32)allocator, (s32)textureMapper2);
    } else {
        if ((s32)typeInfo != 0x40000000) return (nw::gfx::ResTextureMapper*)v;
        v = ((s32 (*)(s32, s32, s32))sCloneProceduralTextureMapperFunc)((s32)textureMapper2, (s32)allocator, (s32)textureMapper2);
    }
    if (v != 0) field<s32>(v, 0x4) = (s32)allocator;
    return (nw::gfx::ResTextureMapper*)v;
}

void nw::gfx::destroyClonedTextureMapper(nw::gfx::ResTextureMapper** textureMapper)
{
    nw::gfx::ResTextureMapper* textureMapper2 = *textureMapper;
    nw::os::IAllocator* allocator = textureMapper2->mAllocator;
    if (allocator) {
        u32 typeInfo = textureMapper2->mTypeInfo;
        if ((s32)typeInfo == (s32)(s32)0x80000000) {
            ((void (*)(s32, s32))sDestroyPixelBasedTextureMapperFunc)((s32)textureMapper2, (s32)allocator);
            return;
        }
        if ((s32)typeInfo == 0x40000000) ((void (*)(s32, s32))sDestroyProceduralTextureMapperFunc)((s32)textureMapper2, (s32)allocator);
    }
}

s32 nw::gfx::Model::initialize(nw::os::IAllocator* allocator)
{
    s32 activatorHandle[3];
    nw::gfx::BufferedMaterialActivator* bufferedMaterialActivator;
    s32 v = 0;
    s32 result = nw::gfx::TransformNode::initialize(allocator) | v;
    s32 v4 = result;
    if ((result & (s32)0x80000000) >= 0) {
        result = createMeshes(allocator) | v4;
        s32 v6 = result;
        if ((result & (s32)0x80000000) >= 0) {
            result = createMeshNodeVisibilities(allocator) | v6;
            s32 v8 = result;
            if ((result & (s32)0x80000000) >= 0) {
                result = createMaterials(allocator) | v8;
                s32 v10 = result;
                if ((result & (s32)0x80000000) >= 0) {
                    result = createRenderCallbacks(allocator) | v10;
                    s32 v12 = result;
                    if ((result & (s32)0x80000000) >= 0) {
                        result = createAnimGroups(allocator) | v12;
                        s32 v14 = result & (s32)0x80000000;
                        s32 v15 = result;
                        if (v14 >= 0) {
                            field<s32>(activatorHandle, 0x8) = 1;
                            if ((field<u8>(activatorHandle, 0x8) & ~mShareFlags) != 0) {
                                MaterialBufferOption bufferOption = mModelDescription->mBufferOption;
                                MaterialBufferOption v16 = bufferOption;
                                s32 v17 = 0;
                                if (v16 != v17) {
                                    v16 = bufferOption;
                                    v17 = 0x1000;
                                }
                                if (v16 != v17) {
                                    bufferedMaterialActivator = nw::gfx::BufferedMaterialActivator::create(allocator);
                                } else {
                                    bufferedMaterialActivator = (nw::gfx::BufferedMaterialActivator*)nw::gfx::UnbufferedMaterialActivator::create(allocator);
                                }
                                nw::gfx::BufferedMaterialActivator* activator = bufferedMaterialActivator;
                                if (!activator) {
                                    v = (s32)(s32)0x80000000;
                                } else {
                                    field<s32>(activatorHandle, 0x0) = (s32)activator;
                                    field<u8>(activatorHandle, 0x4) = 1;
                                    if ((u32)(s32)&mMaterialActivator != (u32)(s32)activatorHandle) {
                                        s32 v20 = field<s32>(activatorHandle, 0x0);
                                        s32 v21 = field<s32>(activatorHandle, 0x4);
                                        field<s32>(activatorHandle, 0x0) = (s32)mMaterialActivator;
                                        field<u8>(activatorHandle, 0x4) = mIsMaterialActivatorOwner;
                                        mMaterialActivator = (nw::gfx::IMaterialActivator*)v20;
                                        mIsMaterialActivatorOwner = v21;
                                    }
                                    s32 v22 = field<s32>(activatorHandle, 0x0);
                                    if (v22 != 0 && field<u8>(activatorHandle, 0x4) != 0) {
                                        vcall<void>(v22, 0x0);
                                        s32 v25 = field<s32>(v22, 0x4);
                                        vcall<void>(v25, 0xC, v22);
                                    }
                                }
                            }
                            result = v | v15;
                        }
                    }
                }
            }
        }
    }
    return result;
}

s32 nw::gfx::Model::createRenderCallbacks(nw::os::IAllocator* allocator)
{
    s32 v16;
    s32 postCallbacks;
    s32 v6;
    s32 v7;
    nw::gfx::ModelDescription* modelDescription = mModelDescription;
    s32 v = 0;
    if (!modelDescription->mIsFixedSizeMemory) {
        s32 preCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (preCallbacks == 0) {
            preCallbacks = v;
        } else {
            field<s32>(preCallbacks, 0x0) = (s32)allocator;
            field<s32>(preCallbacks, 0x4) = (s32)allocator;
            field<s32>(preCallbacks, 0x8) = v;
            field<s32>(preCallbacks, 0xC) = v;
            field<s32>(preCallbacks, 0x10) = 0x40000000;
        }
        mPreRenderCallbacks = (nw::ut::MoveArray*)preCallbacks;
        postCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (postCallbacks != 0) {
            field<s32>(postCallbacks, 0x0) = (s32)allocator;
            field<s32>(postCallbacks, 0x4) = (s32)allocator;
            field<s32>(postCallbacks, 0x8) = v;
            v6 = postCallbacks + 4;
            field<s32>(postCallbacks, 0xC) = v;
            v7 = 0x40000000;
            goto L92;
        }
    } else {
        s32 maxCallbackNum = modelDescription->mMaxCallbackNum;
        if (maxCallbackNum != 0) {
            s32 fixedPreCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
            if (fixedPreCallbacks == 0) {
                fixedPreCallbacks = v;
            } else {
                s32 v10 = vcall<s32>(allocator, 0x8, maxCallbackNum << 2, 4);
                if (v10 == 0) {
                    vcall<void>(allocator, 0xC, fixedPreCallbacks);
                    fixedPreCallbacks = v;
                } else {
                    field<s32>(fixedPreCallbacks, 0x0) = (s32)allocator;
                    field<s32>(fixedPreCallbacks, 0x8) = v10;
                    field<s32>(fixedPreCallbacks, 0x4) = (s32)allocator;
                    field<s32>(fixedPreCallbacks, 0xC) = v10;
                    field<s32>(fixedPreCallbacks, 0x10) = (field<s32>(fixedPreCallbacks, 0x10) & (s32)0xC0000000 | maxCallbackNum) & 0x3FFFFFFF;
                }
            }
            mPreRenderCallbacks = (nw::ut::MoveArray*)fixedPreCallbacks;
            s32 maxCallbackNum2 = mModelDescription->mMaxCallbackNum;
            s32 fixedPostCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
            if (fixedPostCallbacks == 0) {
                v16 = v;
            } else {
                s32 v17 = vcall<s32>(allocator, 0x8, maxCallbackNum2 << 2, 4);
                if (v17 == 0) {
                    vcall<void>(allocator, 0xC, fixedPostCallbacks);
                    v16 = v;
                } else {
                    field<s32>(fixedPostCallbacks, 0x0) = (s32)allocator;
                    field<s32>(fixedPostCallbacks, 0x8) = v17;
                    field<s32>(fixedPostCallbacks, 0x4) = (s32)allocator;
                    field<s32>(fixedPostCallbacks, 0xC) = v17;
                    v16 = fixedPostCallbacks;
                    field<s32>(fixedPostCallbacks, 0x10) = (field<s32>(fixedPostCallbacks, 0x10) & (s32)0xC0000000 | maxCallbackNum2) & 0x3FFFFFFF;
                }
            }
            mPostRenderCallbacks = (nw::ut::MoveArray*)v16;
            goto L6F;
        }
        s32 v21 = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (v21 == 0) {
            v21 = v;
        } else {
            field<s32>(v21, 0x0) = (s32)allocator;
            field<s32>(v21, 0x4) = (s32)allocator;
            field<s32>(v21, 0x8) = v;
            field<s32>(v21, 0xC) = v;
            field<s32>(v21, 0x10) = 0;
        }
        mPreRenderCallbacks = (nw::ut::MoveArray*)v21;
        postCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (postCallbacks != 0) {
            field<s32>(postCallbacks, 0x0) = (s32)allocator;
            field<s32>(postCallbacks, 0x4) = (s32)allocator;
            field<s32>(postCallbacks, 0x8) = v;
            v6 = postCallbacks + 4;
            field<s32>(postCallbacks, 0xC) = v;
            v7 = 0;
            goto L92;
        }
    }
    postCallbacks = v;
    goto L2A;
L92:;
    field<s32>(v6, 0xC) = v7;
L2A:;
    mPostRenderCallbacks = (nw::ut::MoveArray*)postCallbacks;
L6F:;
    if (!mPreRenderCallbacks || !mPostRenderCallbacks) v = (s32)(s32)0x80000000;
    return v;
}

s32 nw::gfx::Model::createMaterials(nw::os::IAllocator* allocator)
{
    s32 v5;
    s32 result = 0;
    if (((u8)1 & ~mShareFlags) != 0) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 materialNum = field<s32>(resource, 0xBC);
        if (materialNum != 0) {
            s32 materials = vcall<s32>(allocator, 0x8, materialNum << 2, 4);
            if (materials == 0) result |= (s32)0x80000000;
            v5 = result;
            if ((result & (s32)0x80000000) < 0) return v5;
            nw::gfx::Material** materialsBegin = mMaterialsBegin;
            mMaterialsEnd = materialsBegin;
            nw::os::IAllocator* materialsAllocator = mMaterialsAllocator;
            if (materialsAllocator && materialsBegin) vcall<void>(materialsAllocator, 0xC, (s32)materialsBegin);
            u32 materialsCapacity = mMaterialsCapacity;
            mMaterialsBegin = (nw::gfx::Material**)materials;
            mMaterialsAllocator = allocator;
            mMaterialsCapacity = (materialsCapacity & (s32)0xC0000000 | materialNum) & 0x3FFFFFFF;
            mMaterialsEnd = (nw::gfx::Material**)materials;
            MaterialBufferOption bufferOption = mBufferOption;
            s32 i = 0;
            if (materialNum > 0) {
                do {
                    s32 v8 = field<s32>(resource, 0xC0);
                    nw::gfx::ResMaterialData* resMaterialData = v8 == 0 ? NULL : (nw::gfx::ResMaterialData*)((u8*)resource + v8 + 0xC0);
                    if (resMaterialData) {
                        s32 v9 = (s32)((u8*)resMaterialData + i * 16);
                        s32 v10 = field<s32>(v9, 0x28);
                        resMaterialData = v10 == 0 ? NULL : (nw::gfx::ResMaterialData*)(v9 + v10 + 0x28);
                    }
                    nw::gfx::Material* material = nw::gfx::Material::create(resMaterialData, bufferOption == cMaterialBufferOption_None ? bufferOption : 1, this, allocator);
                    if (!material) result |= (s32)0x80000000;
                    if ((s32)((u32)result >> 0x1F) != 0) break;
                    nw::gfx::Material** materialsEnd = mMaterialsEnd;
                    i++;
                    mMaterialsEnd = &materialsEnd[1];
                    if (materialsEnd) *materialsEnd = material;
                } while (i < materialNum);
            }
        }
    } else {
        nw::gfx::ModelDescription* modelDescription = mModelDescription;
        mBufferOption = modelDescription->mSharedMaterialModel->mBufferOption;
        nw::gfx::Model* sharedMaterialModel = modelDescription->mSharedMaterialModel;
        s32 sharedMaterialNum = (s32)((u8*)sharedMaterialModel->mMaterialsEnd + -(s32)sharedMaterialModel->mMaterialsBegin) >> 2;
        s32 sharedMaterials = vcall<s32>(allocator, 0x8, sharedMaterialNum << 2, 4);
        if (sharedMaterials == 0) result |= (s32)0x80000000;
        v5 = result;
        if ((result & (s32)0x80000000) < 0) return v5;
        nw::gfx::Material** materialsBegin2 = mMaterialsBegin;
        mMaterialsEnd = materialsBegin2;
        nw::os::IAllocator* materialsAllocator2 = mMaterialsAllocator;
        if (materialsAllocator2 && materialsBegin2) vcall<void>(materialsAllocator2, 0xC, (s32)materialsBegin2);
        u32 materialsCapacity2 = mMaterialsCapacity;
        mMaterialsBegin = (nw::gfx::Material**)sharedMaterials;
        mMaterialsAllocator = allocator;
        mMaterialsCapacity = (materialsCapacity2 & (s32)0xC0000000 | sharedMaterialNum) & 0x3FFFFFFF;
        s32 j = 0;
        mMaterialsEnd = (nw::gfx::Material**)sharedMaterials;
        if (sharedMaterialNum > 0) {
            do {
                nw::gfx::Material** materialsEnd2 = mMaterialsEnd;
                nw::gfx::Material* sharedMaterial = mModelDescription->mSharedMaterialModel->mMaterialsBegin[j];
                mMaterialsEnd = &materialsEnd2[1];
                j++;
                if (materialsEnd2) *materialsEnd2 = sharedMaterial;
            } while (j < sharedMaterialNum);
        }
    }
    v5 = result;
    return v5;
}

s32 nw::gfx::Model::createMeshes(nw::os::IAllocator* allocator)
{
    s32 v23;
    s32 v11;
    s32 result = 0;
    nw::gfx::ResTransformNode* resource = mResource;
    s32 meshNum = field<s32>(resource, 0xB4);
    if (meshNum != 0) {
        s32 meshOffsets = vcall<s32>(allocator, 0x8, meshNum << 2, 4);
        if (meshOffsets != 0 && meshNum > 0) {
            s32 v5 = meshOffsets - 4;
            if ((meshNum & 1) != 0) {
                field<s32>(v5, 0x4) = 0;
                v5 += 4;
            }
            s32 v6 = meshNum >> 1;
            if (v6 != 0) {
                do {
                    field<s32>(v5, 0x4) = 0;
                    v6--;
                    field<s32>(v5, 0x8) = 0;
                    v5 += 8;
                } while (v6 != 0);
            }
        }
        s32 meshes = vcall<s32>(allocator, 0x8, meshNum * 0x88, 4);
        if (meshOffsets == 0) {
            if (meshes != 0) vcall<void>(allocator, 0xC, meshes);
        } else {
            if (meshes != 0) {
                v11 = result;
                goto L3C;
            }
            vcall<void>(allocator, 0xC, meshOffsets);
        }
        v11 = (s32)(s32)0x80000000;
        result = v11;
    L3C:;
        s32 v14 = v11;
        if ((v11 & (s32)0x80000000) >= 0) {
            for (s32 i = 0; i < meshNum; i++) {
                s32 resMeshesOffset = field<s32>(resource, 0xB8);
                s32 resMeshOffsets = (s32)(resMeshesOffset == 0 ? NULL : (u8*)resource + resMeshesOffset + 0xB8);
                void* resMesh = (void*)field<s32>(resMeshOffsets, i * 4);
                s32 v17 = resMeshOffsets + (i << 2);
                void* p2 = resMesh;
                if (p2) resMesh = (u8*)resMesh + v17;
                s32 v18 = i * 0x11;
                if (!p2) resMesh = NULL;
                void* mesh = (void*)(meshes + (v18 << 3));
                memcpy(mesh, resMesh, 0x84);
                nw::gfx::ResTransformNode* resource2 = mResource;
                if (resource2) {
                    field<s32>(mesh, 0x20) = (s32)((u8*)resource2 + -(s32)mesh - 0x20);
                } else {
                    field<s32>(mesh, 0x20) = 0;
                }
                if (mesh) {
                    field<s32>(meshOffsets, i * 4) = (s32)((u8*)mesh + -meshOffsets - i * 4);
                } else {
                    field<s32>(meshOffsets, i * 4) = 0;
                }
            }
            mMeshOffsetsBegin = (s32*)meshOffsets;
            mMeshOffsetsEnd = (s32*)(meshOffsets + (meshNum << 2));
            s32 isModelVisible = field<u8>(resource, 0xD4);
            if (isModelVisible != 0) isModelVisible = 1;
            mOriginalIsModelVisible = isModelVisible;
            s32 originalMeshVisibilities = vcall<s32>(allocator, 0x8, meshNum, 4);
            if (originalMeshVisibilities == 0) {
                v23 = v14 | (s32)0x80000000;
                result = v23;
            } else {
                v23 = result;
            }
            if ((v23 & (s32)0x80000000) >= 0) {
                bool* originalMeshVisibilitiesBegin = mOriginalMeshVisibilitiesBegin;
                mOriginalMeshVisibilitiesEnd = originalMeshVisibilitiesBegin;
                nw::os::IAllocator* originalMeshVisibilitiesAllocator = mOriginalMeshVisibilitiesAllocator;
                if (originalMeshVisibilitiesAllocator && originalMeshVisibilitiesBegin) vcall<void>(originalMeshVisibilitiesAllocator, 0xC, (s32)originalMeshVisibilitiesBegin);
                s32 v26 = mOriginalMeshVisibilitiesCapacity & (s32)0xC0000000 | meshNum;
                mOriginalMeshVisibilitiesAllocator = allocator;
                mOriginalMeshVisibilitiesBegin = (bool*)originalMeshVisibilities;
                mOriginalMeshVisibilitiesCapacity = v26 & 0x3FFFFFFF;
                s32 j = 0;
                mOriginalMeshVisibilitiesEnd = (bool*)originalMeshVisibilities;
                if (meshNum <= 0) return result;
                for (;;) {
                    s32* meshOffsetsBegin = mMeshOffsetsBegin;
                    s32 meshOffset = meshOffsetsBegin[j];
                    s32* p5 = &meshOffsetsBegin[j];
                    j++;
                    u8 isMeshVisible = field<u8>(meshOffset == 0 ? NULL : (u8*)p5 + meshOffset, 0x24);
                    s32 v28 = isMeshVisible;
                    bool* originalMeshVisibilitiesEnd = mOriginalMeshVisibilitiesEnd;
                    if (isMeshVisible != 0) v28 = 1;
                    mOriginalMeshVisibilitiesEnd = &originalMeshVisibilitiesEnd[1];
                    if (originalMeshVisibilitiesEnd) *originalMeshVisibilitiesEnd = v28;
                    if (j >= meshNum) return result;
                }
            }
        } else {
            v23 = v14;
        }
        return v23;
    }
    return result;
}

void nw::gfx::Model::bindMaterialAnimTargets(nw::gfx::AnimGroup* animGroup)
{
    nw::ut::ResDictionary* materialDictionary;
    nw::anim::ResMaterialAnimMember* resMember;
    s32 i;
    nw::gfx::ResMaterialData* objectMaterial;
    s32 nameOffset;
    s32 v6;
    const char* materialName;
    nw::gfx::ResTransformNode* resource;
    s32 materialsOffset;
    s32 materials;
    const char* p2;
    s32 v9;
    s32 materialIndex;
    nw::gfx::ResMaterialData* targetMaterial;
    s32 memberNum = animGroup->mResAnimGroup->mMemberNum;
    for (i = 0; i < memberNum; i++) {
        nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
        s32 membersOffset = resAnimGroup->mMembersOffset;
        s32 member = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
        if (member != 0) {
            s32 v2 = member + (i << 4);
            s32 memberOffset = field<s32>(v2, 0x28);
            member = memberOffset == 0 ? 0 : v2 + memberOffset + 0x28;
        }
        resMember = (nw::anim::ResMaterialAnimMember*)member;
        switch (field<s32>(member, 0x10)) {
        case 1:
            nameOffset = field<s32>(member, 0x1C);
            v6 = member + 0x1C;
            if (nameOffset != 0) goto L34;
            break;
        case 2:
            nameOffset = field<s32>(member, 0x1C);
            v6 = member + 0x1C;
            if (nameOffset != 0) goto L34;
            break;
        case 3:
            nameOffset = field<s32>(member, 0x1C);
            v6 = member + 0x1C;
            if (nameOffset != 0) goto L34;
            break;
        case 4:
            nameOffset = field<s32>(member, 0x1C);
            v6 = member + 0x1C;
            if (nameOffset != 0) goto L34;
            break;
        case 5:
            nameOffset = field<s32>(member, 0x1C);
            v6 = member + 0x1C;
            if (nameOffset != 0) goto L34;
            break;
        case 0: default:
            materialIndex = 0;
            goto L51;
        }
        materialName = NULL;
        goto L37;
    L34:;
        materialName = (const char*)(nameOffset + v6);
    L37:;
        resource = mResource;
        materialsOffset = field<s32>(resource, 0xC0);
        materials = (s32)(materialsOffset == 0 ? NULL : (u8*)resource + materialsOffset + 0xC0);
        p2 = (const char*)materials;
        v9 = 0;
        if ((u32)(s32)p2 != (u32)v9) {
            p2 = materialName;
            v9 = 0;
        }
        materialDictionary = (nw::ut::ResDictionary*)materials;
        if ((u32)(s32)p2 != (u32)v9) {
            nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode(&materialDictionary, materialName, strlen(materialName));
            if (resDictionaryNode) {
                materialIndex = (s32)((u8*)resDictionaryNode + -(s32)materialDictionary - 0x1C) >> 4;
                goto L51;
            }
        }
        materialIndex = -1;
    L51:;
        nw::gfx::Material* material = mMaterialsBegin[materialIndex];
        animGroup->mTargetIndicesBegin[i] = materialIndex;
        bool isBuffered = material->isAnimTargetBuffered(resMember->mObjectType);
        if (!isBuffered) {
            targetMaterial = material->mOriginal;
        } else {
            s32 v14 = material->mBufferNum <= 0 ? 0 : 1;
            targetMaterial = v14 != 0 ? *material->mBuffersBegin : NULL;
        }
        void* target = material->getAnimTarget(&resMember, targetMaterial);
        s32 resMember2 = (s32)resMember;
        if (field<s32>(resMember2, 0x10) == 2) {
            s32 v15 = field<s32>(target, 0xC);
            target = v15 == 0 ? NULL : (u8*)target + v15 + 0xC;
        }
        animGroup->mTargetsBegin[i] = (u8*)target + field<s32>(resMember2, 0x8);
        bool v16 = material->isAnimTargetBuffered(resMember->mObjectType);
        if (!v16) {
            objectMaterial = material->mOriginal;
        } else {
            s32 v18 = material->mBufferNum <= 0 ? 0 : 1;
            objectMaterial = v18 != 0 ? *material->mBuffersBegin : NULL;
        }
        animGroup->mTargetObjectsBegin[i] = material->getAnimTarget(&resMember, objectMaterial);
        bool hasOriginalValue = material->isAnimTargetBuffered(resMember->mObjectType);
        if (hasOriginalValue) {
            void* originalValue = material->getAnimTarget(&resMember, material->mOriginal);
            s32 resMember3 = (s32)resMember;
            if (field<s32>(resMember3, 0x10) == 2) {
                s32 v21 = field<s32>(originalValue, 0xC);
                originalValue = v21 == 0 ? NULL : (u8*)originalValue + v21 + 0xC;
            }
            animGroup->mOriginalValues[i] = (u8*)originalValue + field<s32>(resMember3, 0x8);
        }
    }
}

s32 nw::gfx::Model::createAnimGroups(nw::os::IAllocator* allocator)
{
    s32 b38[2];
    nw::anim::ResAnimGroup* resAnimGroup;
    nw::gfx::AnimGroup* animGroup;
    nw::gfx::AnimGroup* newAnimGroup;
    s32 v = 0;
    s32 result = v;
    nw::gfx::AnimBinding* animBinding = mAnimBinding;
    if (animBinding) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 i = 0;
        s32 animGroupNum = resource->mAnimGroupNum;
        if (animGroupNum > 0) {
            s32 v3 = v;
            do {
                s32 animGroupsOffset = resource->mAnimGroupsOffset;
                s32 resGroup = (s32)(animGroupsOffset == 0 ? (u8*)(void*)v3 : (u8*)resource + animGroupsOffset + 0x2C);
                if (resGroup != 0) {
                    s32 v5 = resGroup + (i << 4);
                    s32 v6 = field<s32>(v5, 0x28);
                    resGroup = v6 == 0 ? v3 : v5 + v6 + 0x28;
                }
                s32 groupType = field<s32>(resGroup, 0xC);
                if (groupType != 2) {
                    if (groupType != 3) goto L59;
                } else {
                    field<s32>(b38, 0x4) = 1;
                    if ((field<u8>(b38, 0x4) & ~mShareFlags) == 0) goto L59;
                }
                resAnimGroup = (nw::anim::ResAnimGroup*)resGroup;
                field<u8>(b38, 0x0) = 1;
                animGroup = (nw::gfx::AnimGroup*)vcall<s32>(allocator, 0x8, 0x68, 4);
                if (animGroup) {
                    new (animGroup) nw::gfx::AnimGroup(resAnimGroup, this, allocator);
                    newAnimGroup = animGroup;
                    s32 initializeResult = animGroup->initialize(field<s8>(b38, 0x0));
                    if ((initializeResult >> 0x1F) + 1 != 0) goto L4A;
                    if (newAnimGroup) {
                        vcall<void>(newAnimGroup, 0x0);
                        nw::os::IAllocator* allocator2 = newAnimGroup->mAllocator;
                        vcall<void>(allocator2, 0xC, (s32)newAnimGroup);
                    }
                }
                newAnimGroup = (nw::gfx::AnimGroup*)v3;
            L4A:;
                if (!newAnimGroup) result |= (s32)0x80000000;
                if ((result & (s32)0x80000000) < 0) break;
                if (groupType == 2) {
                    bindMaterialAnimTargets(newAnimGroup);
                    animBinding->mAnimGroupsBegin[i] = newAnimGroup;
                    mMaterialAnimGroupIndex = i;
                    mMaterialAnimGroup = newAnimGroup;
                } else if (groupType == 3) {
                    bindVisibilityAnimTargets(newAnimGroup);
                    animBinding->mAnimGroupsBegin[i] = newAnimGroup;
                    mVisibilityAnimGroupIndex = i;
                    mVisibilityAnimGroup = newAnimGroup;
                }
            L59:;
                i++;
            } while (i < animGroupNum);
        }
        v = result;
    }
    return v;
}

void nw::gfx::Model::destroyMeshes(nw::os::IAllocator* allocator, s32* meshOffsetsBegin, s32* meshOffsetsEnd)
{
    if (meshOffsetsBegin == meshOffsetsEnd) return;
    s32 meshes = *meshOffsetsBegin;
    if (meshes != 0) meshes = (s32)((u8*)meshOffsetsBegin + meshes);
    vcall<void>(allocator, 0xC, meshes);
    vcall<void>(allocator, 0xC, (s32)meshOffsetsBegin);
}

void nw::gfx::Model::bindVisibilityAnimTargets(nw::gfx::AnimGroup* animGroup)
{
    nw::ut::ResDictionary* nodeDictionary;
    nw::anim::ResVisibilityAnimMember* resMember;
    const char* nodeName;
    s32 nodeIndex;
    nw::gfx::ResMeshNodeVisibility* resMeshNodeVisibility;
    s32 memberNum = animGroup->mResAnimGroup->mMemberNum;
    for (s32 i = 0; i < memberNum; i++) {
        nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
        s32 membersOffset = resAnimGroup->mMembersOffset;
        s32 member = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
        if (member != 0) {
            s32 v2 = member + (i << 4);
            s32 memberOffset = field<s32>(v2, 0x28);
            member = memberOffset == 0 ? 0 : v2 + memberOffset + 0x28;
        }
        resMember = (nw::anim::ResVisibilityAnimMember*)member;
        s32 objectType = field<s32>(member, 0x10);
        if (objectType == 6) {
            s32 visibilityKind = field<s32>(member, 0x14);
            bool* target = NULL;
            if (visibilityKind == 1) {
                target = &mIsModelVisible;
            } else if (visibilityKind == 0) {
                target = &mIsVisible;
            }
            animGroup->mTargetIndicesBegin[i] = -1;
            animGroup->mTargetsBegin[i] = target;
            animGroup->mOriginalValues[i] = &mOriginalIsModelVisible;
        } else if (objectType == 7) {
            s32* meshOffsetsBegin = mMeshOffsetsBegin;
            s32 meshIndex = field<s32>(member != 0 && (field<s32>(member, 0x0) & 0x1000000) != 0 ? member : 0, 0x1C);
            if (meshOffsetsBegin == mMeshOffsetsEnd) {
                nw::gfx::ResTransformNode* resource = mResource;
                s32 v7 = field<s32>(resource, 0xB8);
                meshOffsetsBegin = v7 == 0 ? NULL : (s32*)((u8*)resource + v7 + 0xB8);
            }
            s32 meshOffset = meshOffsetsBegin[meshIndex];
            s32 meshTarget = field<s32>(member, 0x8) + (s32)(meshOffset == 0 ? NULL : (u8*)meshOffsetsBegin + meshIndex * 4 + meshOffset);
            animGroup->mTargetIndicesBegin[i] = meshIndex;
            animGroup->mTargetsBegin[i] = (void*)meshTarget;
            animGroup->mOriginalValues[i] = &mOriginalMeshVisibilitiesBegin[meshIndex];
        } else if (objectType == 8) {
            if (member == 0 || (field<s32>(member, 0x0) & 0x80000) == 0) member = 0;
            s32 nodeNameOffset = field<s32>(member, 0x1C);
            s32 v10 = member + 0x1C;
            if (nodeNameOffset != 0) nodeName = (const char*)(nodeNameOffset + v10);
            nw::gfx::ResTransformNode* resource2 = mResource;
            if (nodeNameOffset == 0) nodeName = NULL;
            s32 v11 = field<s32>(resource2, 0xD0);
            s32 nodeVisibilities = (s32)(v11 == 0 ? NULL : (u8*)resource2 + v11 + 0xD0);
            const char* p2 = (const char*)nodeVisibilities;
            s32 v13 = 0;
            if ((u32)(s32)p2 != (u32)v13) {
                p2 = nodeName;
                v13 = 0;
            }
            nodeDictionary = (nw::ut::ResDictionary*)nodeVisibilities;
            if ((u32)(s32)p2 != (u32)v13) {
                nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode(&nodeDictionary, nodeName, strlen(nodeName));
                if (resDictionaryNode) {
                    nodeIndex = (s32)((u8*)resDictionaryNode + -(s32)nodeDictionary - 0x1C) >> 4;
                    goto L71;
                }
            }
            nodeIndex = -1;
        L71:;
            nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin = mMeshNodeVisibilitiesBegin;
            if (meshNodeVisibilitiesBegin != mMeshNodeVisibilitiesEnd) {
                resMeshNodeVisibility = &meshNodeVisibilitiesBegin[nodeIndex];
            } else {
                nw::gfx::ResTransformNode* resource3 = mResource;
                s32 v17 = field<s32>(resource3, 0xD0);
                resMeshNodeVisibility = v17 == 0 ? NULL : (nw::gfx::ResMeshNodeVisibility*)((u8*)resource3 + v17 + 0xD0);
                if (resMeshNodeVisibility) {
                    nw::gfx::ResMeshNodeVisibility* resMeshNodeVisibility2 = &resMeshNodeVisibility[nodeIndex * 2];
                    s32 v18 = field<s32>(resMeshNodeVisibility2, 0x28);
                    resMeshNodeVisibility = v18 == 0 ? NULL : (nw::gfx::ResMeshNodeVisibility*)((u8*)resMeshNodeVisibility2 + v18 + 0x28);
                }
            }
            s32 nodeTarget = (s32)((u8*)resMeshNodeVisibility + resMember->mTargetOffset);
            animGroup->mTargetIndicesBegin[i] = nodeIndex;
            animGroup->mTargetsBegin[i] = (void*)nodeTarget;
            animGroup->mOriginalValues[i] = &mOriginalMeshNodeVisibilitiesBegin[nodeIndex];
        }
        animGroup->mTargetObjectsBegin[i] = getVisibilityAnimTarget(&resMember);
    }
}

void* nw::gfx::Model::getVisibilityAnimTarget(nw::anim::ResVisibilityAnimMember** member)
{
    nw::ut::ResDictionary* nodeDictionary;
    const char* nodeName;
    s32 nodeIndex;
    s32 targetOffset;
    s32* targetOffsetAddress;
    nw::anim::ResVisibilityAnimMember* member2 = *member;
    AnimObjectType objectType = member2->mObjectType;
    if (objectType == cAnimObjectType_Model) return this;
    if (objectType != cAnimObjectType_Mesh) {
        if (objectType == cAnimObjectType_MeshNodeVisibility) {
            s32 nodeNameOffset = member2->mMeshIndex;
            if (nodeNameOffset != 0) nodeName = (const char*)((u8*)member2 + nodeNameOffset + 0x1C);
            nw::gfx::ResTransformNode* resource2 = mResource;
            if (nodeNameOffset == 0) nodeName = NULL;
            s32 v2 = field<s32>(resource2, 0xD0);
            s32 nodeVisibilities = (s32)(v2 == 0 ? NULL : (u8*)resource2 + v2 + 0xD0);
            const char* p2 = (const char*)nodeVisibilities;
            s32 v4 = 0;
            if ((u32)(s32)p2 != (u32)v4) {
                p2 = nodeName;
                v4 = 0;
            }
            nodeDictionary = (nw::ut::ResDictionary*)nodeVisibilities;
            if ((u32)(s32)p2 != (u32)v4) {
                nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode(&nodeDictionary, nodeName, strlen(nodeName));
                if (resDictionaryNode) {
                    nodeIndex = (s32)((u8*)resDictionaryNode + -(s32)nodeDictionary - 0x1C) >> 4;
                    goto L38;
                }
            }
            nodeIndex = -1;
        L38:;
            nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin = mMeshNodeVisibilitiesBegin;
            if (meshNodeVisibilitiesBegin != mMeshNodeVisibilitiesEnd) return &meshNodeVisibilitiesBegin[nodeIndex];
            nw::gfx::ResTransformNode* resource3 = mResource;
            s32 v8 = field<s32>(resource3, 0xD0);
            s32 v9 = (s32)(v8 == 0 ? NULL : (u8*)resource3 + v8 + 0xD0);
            if (v9 != 0) {
                s32 v10 = v9 + (nodeIndex << 4);
                targetOffset = field<s32>(v10, 0x28);
                targetOffsetAddress = (s32*)(v10 + 0x28);
                if (targetOffset == 0) return NULL;
                return (u8*)targetOffsetAddress + targetOffset;
            }
        }
        return NULL;
    }
    s32 meshIndex = member2->mMeshIndex;
    s32* meshOffsetsBegin = mMeshOffsetsBegin;
    if (meshOffsetsBegin == mMeshOffsetsEnd) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 v = field<s32>(resource, 0xB8);
        meshOffsetsBegin = v == 0 ? NULL : (s32*)((u8*)resource + v + 0xB8);
    }
    targetOffset = meshOffsetsBegin[meshIndex];
    targetOffsetAddress = &meshOffsetsBegin[meshIndex];
    if (targetOffset != 0) return (u8*)targetOffsetAddress + targetOffset;
    return NULL;
}

// The parameters after the resource are a ModelDescription passed by value.
void nw::gfx::Model::addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResModel* resource, u32 nodeFlags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup, MaterialBufferOption bufferOption, nw::gfx::Model* sharedMaterialModel, nw::gfx::Model* sharedMeshNodeVisibilityModel)
{
    s32 nodeFlagsCopy[1];
    s32 v10;
    field<s32>(nodeFlagsCopy, 0x0) = nodeFlags;
    nw::gfx::TransformNode::addInitializeMemorySize(calculator, (nw::gfx::ResTransformNode*)resource, field<s32>(nodeFlagsCopy, 0x0), maxCallbackNum, maxChildNum, maxAnimObjectNumPerGroup);
    s32 alignment = calculator->mAlignment;
    s32 meshNum = resource->mMeshNum;
    s32 meshNodeVisibilityNum = resource->mMeshNodeVisibilityNum;
    s32 alignment2 = calculator->mAlignment;
    s32 alignment3 = calculator->mAlignment;
    s32 alignment4 = calculator->mAlignment;
    s32 alignment5 = calculator->mAlignment;
    s32 size = meshNodeVisibilityNum + ((s32)(((s32)(((s32)(((s32)(((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + (meshNum << 2) + alignment2) - 1 & ~(alignment2 - 1)) + meshNum * 0x88 + alignment3) - 1 & ~(alignment3 - 1)) + meshNum + alignment4) - 1 & ~(alignment4 - 1)) + (meshNodeVisibilityNum << 3) + alignment5) - 1 & ~(alignment5 - 1));
    calculator->mSize = size;
    if (!sharedMaterialModel) {
        s32 materialNum = resource->mMaterialNum;
        s32 i = 0;
        MaterialBufferOption bufferNum = bufferOption;
        s32 alignment6 = calculator->mAlignment;
        if (bufferOption != cMaterialBufferOption_None) bufferNum = cMaterialBufferOption_ShaderParameter;
        calculator->mSize = (size + alignment6 - 1 & ~(alignment6 - 1)) + (materialNum << 2);
        if (materialNum > 0) {
            do {
                s32 materialsOffset = resource->mMaterialsOffset;
                nw::gfx::ResMaterialData* resMaterialData = materialsOffset == 0 ? NULL : (nw::gfx::ResMaterialData*)((u8*)resource + materialsOffset + 0xC0);
                if (resMaterialData) {
                    s32 v4 = (s32)((u8*)resMaterialData + i * 16);
                    s32 v5 = field<s32>(v4, 0x28);
                    resMaterialData = v5 == 0 ? NULL : (nw::gfx::ResMaterialData*)(v4 + v5 + 0x28);
                }
                nw::gfx::addMaterialMemorySize(calculator, resMaterialData, bufferNum, bufferOption);
                i++;
            } while (i < materialNum);
        }
    } else {
        s32 alignment7 = calculator->mAlignment;
        calculator->mSize = (size + alignment7 - 1 & ~(alignment7 - 1)) + ((s32)((u8*)sharedMaterialModel->mMaterialsEnd + -(s32)sharedMaterialModel->mMaterialsBegin) >> 2 << 2);
    }
    if (maxCallbackNum != 0) {
        s32 alignment8 = calculator->mAlignment;
        s32 alignment9 = calculator->mAlignment;
        s32 v8 = ((s32)(((s32)(calculator->mSize + alignment8) - 1 & ~(alignment8 - 1)) + alignment9) + 0x13 & ~(alignment9 - 1)) + (maxCallbackNum << 2);
        calculator->mSize = v8;
        s32 alignment10 = calculator->mAlignment;
        s32 v9 = (v8 + alignment10 - 1 & ~(alignment10 - 1)) + 0x14;
        calculator->mSize = v9;
        s32 alignment11 = calculator->mAlignment;
        v10 = (v9 + alignment11 - 1 & ~(alignment11 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment12 = calculator->mAlignment;
        s32 v11 = (s32)((s32)(calculator->mSize + alignment12) - 1 & ~(alignment12 - 1)) + 0x14;
        calculator->mSize = v11;
        s32 alignment13 = calculator->mAlignment;
        v10 = (v11 + alignment13 - 1 & ~(alignment13 - 1)) + 0x14;
    }
    calculator->mSize = v10;
    if (field<u8>(nodeFlagsCopy, 0x1) != 0) {
        s32 animGroupNum = resource->mAnimGroupNum;
        for (s32 j = 0; j < animGroupNum; j++) {
            s32 animGroupsOffset = resource->mAnimGroupsOffset;
            s32 resAnimGroups = (s32)(animGroupsOffset == 0 ? NULL : (u8*)resource + animGroupsOffset + 0x2C);
            nw::anim::ResAnimGroup* resAnimGroup = (nw::anim::ResAnimGroup*)resAnimGroups;
            if (resAnimGroups != 0) {
                s32 v13 = resAnimGroups + (j << 4);
                s32 v14 = field<s32>(v13, 0x28);
                resAnimGroup = v14 == 0 ? NULL : (nw::anim::ResAnimGroup*)(v14 + v13 + 0x28);
            }
            s32 type = resAnimGroup->mType;
            if (type == 2 || type == 3) {
                s32 alignment14 = calculator->mAlignment;
                calculator->mSize = (s32)((s32)(calculator->mSize + alignment14) - 1 & ~(alignment14 - 1)) + 0x68;
                nw::gfx::AnimGroup::addInitializeMemorySize(calculator, resAnimGroup, true);
            }
        }
    }
    if (!sharedMaterialModel) {
        s32 alignment15 = calculator->mAlignment;
        calculator->mSize = (s32)((s32)(calculator->mSize + alignment15) - 1 & ~(alignment15 - 1)) + 8;
    }
}

s32 nw::gfx::Model::createMeshNodeVisibilities(nw::os::IAllocator* allocator)
{
    s32 resNodeVisibility;
    s32 nodeNum;
    s32 v5;
    nw::gfx::ResTransformNode* resource = mResource;
    s32 result = 0;
    if (((u8)2 & ~mShareFlags) != 0) {
        nodeNum = field<s32>(resource, 0xCC);
        if (nodeNum == 0) goto LB4;
        s32 nodeVisibilities = vcall<s32>(allocator, 0x8, nodeNum << 3, 4);
        if (nodeVisibilities == 0) result = (s32)(s32)0x80000000;
        v5 = result;
        if ((result & (s32)0x80000000) < 0) return v5;
        nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin = mMeshNodeVisibilitiesBegin;
        nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesEnd = mMeshNodeVisibilitiesEnd;
        s32 i = 1;
        s32 v6 = i;
        if (i + ((s32)((u8*)meshNodeVisibilitiesEnd + -(s32)meshNodeVisibilitiesBegin) >> 3) > 1) {
            do {
                i++;
            } while (v6 + ((s32)((u8*)meshNodeVisibilitiesEnd + -(s32)meshNodeVisibilitiesBegin) >> 3) > i);
        }
        mMeshNodeVisibilitiesEnd = meshNodeVisibilitiesBegin;
        nw::os::IAllocator* meshNodeVisibilitiesAllocator = mMeshNodeVisibilitiesAllocator;
        if (meshNodeVisibilitiesAllocator && meshNodeVisibilitiesBegin) vcall<void>(meshNodeVisibilitiesAllocator, 0xC, (s32)meshNodeVisibilitiesBegin);
        u32 meshNodeVisibilitiesCapacity = mMeshNodeVisibilitiesCapacity;
        mMeshNodeVisibilitiesAllocator = allocator;
        mMeshNodeVisibilitiesBegin = (nw::gfx::ResMeshNodeVisibility*)nodeVisibilities;
        mMeshNodeVisibilitiesEnd = (nw::gfx::ResMeshNodeVisibility*)nodeVisibilities;
        mMeshNodeVisibilitiesCapacity = (meshNodeVisibilitiesCapacity & (s32)0xC0000000 | nodeNum) & 0x3FFFFFFF;
        s32 j = 0;
        if (nodeNum > 0) {
            do {
                s32 v9 = field<s32>(resource, 0xD0);
                s32 v10 = (s32)(v9 == 0 ? NULL : (u8*)resource + v9 + 0xD0);
                if (v10 == 0) {
                    resNodeVisibility = 0;
                } else {
                    s32 v12 = v10 + (j << 4);
                    s32 v13 = field<s32>(v12, 0x28);
                    resNodeVisibility = v13 == 0 ? 0 : v13 + v12 + 0x28;
                }
                j++;
                s32 v14 = field<s32>(resNodeVisibility, 0x4);
                s32 nameOffset = field<s32>(resNodeVisibility, 0x0);
                nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesEnd2 = mMeshNodeVisibilitiesEnd;
                mMeshNodeVisibilitiesEnd = (nw::gfx::ResMeshNodeVisibility*)((u8*)meshNodeVisibilitiesEnd2 + 0x8);
                if (meshNodeVisibilitiesEnd2) {
                    field<s32>(meshNodeVisibilitiesEnd2, 0x4) = v14;
                    meshNodeVisibilitiesEnd2->mNameOffset = nameOffset;
                }
            } while (j < nodeNum);
        }
    } else {
        nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesEnd3 = mMeshNodeVisibilitiesEnd;
        nw::gfx::Model* sharedMeshNodeVisibilityModel = mModelDescription->mSharedMeshNodeVisibilityModel;
        nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin2 = sharedMeshNodeVisibilityModel->mMeshNodeVisibilitiesBegin;
        nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin3 = mMeshNodeVisibilitiesBegin;
        nodeNum = (s32)((u8*)sharedMeshNodeVisibilityModel->mMeshNodeVisibilitiesEnd + -(s32)meshNodeVisibilitiesBegin2) >> 3;
        s32 k = 1;
        s32 v16 = k;
        if (k + ((s32)((u8*)meshNodeVisibilitiesEnd3 + -(s32)meshNodeVisibilitiesBegin3) >> 3) > 1) {
            do {
                k++;
            } while (v16 + ((s32)((u8*)meshNodeVisibilitiesEnd3 + -(s32)meshNodeVisibilitiesBegin3) >> 3) > k);
        }
        mMeshNodeVisibilitiesEnd = meshNodeVisibilitiesBegin3;
        nw::os::IAllocator* meshNodeVisibilitiesAllocator2 = mMeshNodeVisibilitiesAllocator;
        if (meshNodeVisibilitiesAllocator2 && meshNodeVisibilitiesBegin3) vcall<void>(meshNodeVisibilitiesAllocator2, 0xC, (s32)meshNodeVisibilitiesBegin3);
        mMeshNodeVisibilitiesCapacity = (mMeshNodeVisibilitiesCapacity & (s32)0xC0000000 | nodeNum) & 0x3FFFFFFF;
        mMeshNodeVisibilitiesAllocator = NULL;
        mMeshNodeVisibilitiesBegin = meshNodeVisibilitiesBegin2;
        mMeshNodeVisibilitiesEnd = &meshNodeVisibilitiesBegin2[nodeNum];
    }
    if (nodeNum != 0) {
        s32 originalVisibilities = vcall<s32>(allocator, 0x8, nodeNum, 4);
        if (originalVisibilities == 0) result |= (s32)0x80000000;
        v5 = result;
        if ((result & (s32)0x80000000) < 0) return v5;
        bool* originalMeshNodeVisibilitiesBegin = mOriginalMeshNodeVisibilitiesBegin;
        mOriginalMeshNodeVisibilitiesEnd = originalMeshNodeVisibilitiesBegin;
        nw::os::IAllocator* originalMeshNodeVisibilitiesAllocator = mOriginalMeshNodeVisibilitiesAllocator;
        if (originalMeshNodeVisibilitiesAllocator && originalMeshNodeVisibilitiesBegin) vcall<void>(originalMeshNodeVisibilitiesAllocator, 0xC, (s32)originalMeshNodeVisibilitiesBegin);
        u32 originalMeshNodeVisibilitiesCapacity = mOriginalMeshNodeVisibilitiesCapacity;
        mOriginalMeshNodeVisibilitiesBegin = (bool*)originalVisibilities;
        mOriginalMeshNodeVisibilitiesAllocator = allocator;
        mOriginalMeshNodeVisibilitiesCapacity = (originalMeshNodeVisibilitiesCapacity & (s32)0xC0000000 | nodeNum) & 0x3FFFFFFF;
        s32 m = 0;
        mOriginalMeshNodeVisibilitiesEnd = (bool*)originalVisibilities;
        if (nodeNum > 0) {
            do {
                s32 v23 = field<s32>(resource, 0xD0);
                s32 resNode = (s32)(v23 == 0 ? NULL : (u8*)resource + v23 + 0xD0);
                if (resNode != 0) {
                    s32 v25 = resNode + (m << 4);
                    s32 v26 = field<s32>(v25, 0x28);
                    resNode = v26 == 0 ? 0 : v25 + v26 + 0x28;
                }
                u8 isNodeVisible = field<u8>(resNode, 0x4);
                m++;
                s32 v28 = isNodeVisible;
                bool* originalMeshNodeVisibilitiesEnd = mOriginalMeshNodeVisibilitiesEnd;
                if (isNodeVisible != 0) v28 = 1;
                mOriginalMeshNodeVisibilitiesEnd = &originalMeshNodeVisibilitiesEnd[1];
                if (originalMeshNodeVisibilitiesEnd) *originalMeshNodeVisibilitiesEnd = v28;
            } while (m < nodeNum);
        }
    }
LB4:;
    v5 = result;
    return v5;
}

nw::gfx::Model* nw::gfx::Model::create(nw::gfx::TransformNode* parent, nw::gfx::ResModel* resource, const nw::gfx::ModelDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneNode* child;
    nw::gfx::TransformNode* model;
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::ResModel* resModel = resource;
    if (!resModel || (0x40000012 & ~resModel->mTypeInfo) != 0) resModel = NULL;
    nw::gfx::ResModel* modelResource = resModel;
    nw::gfx::TransformNode* memory = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x220, 4);
    if (!memory) {
        model = NULL;
    } else {
        new (memory) nw::gfx::TransformNode(allocator, (nw::gfx::ResTransformNode*)modelResource, description);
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
        sead::Matrix34f* matrix34f = (sead::Matrix34f*)((u8*)model + 0x18C);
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
        nn::math::MTX34Copy(matrix34f, &sIdentityMtx34);
        sead::Matrix34f* matrix34f2 = (sead::Matrix34f*)((u8*)model + 0x1BC);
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
        nn::math::MTX34Copy(matrix34f2, &sIdentityMtx34);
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
        bool isVisible = modelResource->mIsVisible;
        if (isVisible) isVisible = true;
        field<u8>(model, 0x1F6) = isVisible;
    }
    model->initialize(allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || (parent2 != model && !parent2->isDescendantOf(model))) && !model->mParent) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 isAdded = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    isAdded = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 v9 = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildren = v9;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 v13 = newChildren;
                        do {
                            s32 v14 = v13;
                            if (v14 != 0) child = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (v14 != 0) field<s32>(v13, 0x0) = (s32)child;
                            v13 += 4;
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
                    isAdded = 1;
                } else {
                    isAdded = 0;
                }
                if (isAdded == 0) goto LFF;
            }
            childrenEnd2 = parent->mChildrenEnd;
            if (childrenEnd2) *childrenEnd2 = model;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        LFF:;
            if (isAdded != 0) model->mParent = parent->mChildrenOwner;
        }
    }
    return (nw::gfx::Model*)model;
}

s32 nw::gfx::Material::createBuffers(nw::os::IAllocator* allocator)
{
    nw::gfx::CloneMaterialResult cloneMaterialResult;
    s32 bufferArray[4];
    s32 bufferNum = mBufferNum;
    s32 result = 0;
    MaterialBufferOption bufferOption = mOwnerModel->mBufferOption;
    if (bufferNum != 0) {
        s32 buffers = vcall<s32>(allocator, 0x8, bufferNum << 2, 4);
        if (buffers == 0) result |= (s32)0x80000000;
        if ((result & (s32)0x80000000) >= 0) {
            s32 bufferNum2 = mBufferNum;
            field<s32>(bufferArray, 0x4) = buffers;
            field<s32>(bufferArray, 0x8) = buffers;
            s32 v4 = (field<s32>(bufferArray, 0xC) & (s32)0xC0000000 | bufferNum2) & 0x3FFFFFFF;
            field<s32>(bufferArray, 0x0) = (s32)allocator;
            field<s32>(bufferArray, 0xC) = v4;
            if ((u32)(s32)&mBuffersAllocator != (u32)(s32)bufferArray) {
                s32 v5 = field<s32>(bufferArray, 0x4);
                s32 v6 = field<s32>(bufferArray, 0x8);
                field<s32>(bufferArray, 0x4) = (s32)mBuffersBegin;
                s32 v7 = field<s32>(bufferArray, 0xC);
                field<s32>(bufferArray, 0x8) = (s32)mBuffersEnd;
                field<s32>(bufferArray, 0xC) = mBuffersCapacity;
                field<s32>(bufferArray, 0x0) = (s32)mBuffersAllocator;
                mBuffersEnd = (nw::gfx::ResMaterialData**)v6;
                mBuffersCapacity = v7;
                mBuffersBegin = (nw::gfx::ResMaterialData**)v5;
                mBuffersAllocator = allocator;
            }
            s32 v8 = field<s32>(bufferArray, 0x4);
            s32 i = 1;
            s32 v9 = i;
            s32 v10 = field<s32>(bufferArray, 0x8) - v8;
            if (i + (v10 >> 2) > 1) {
                do {
                    i++;
                } while (v9 + (v10 >> 2) > i);
            }
            s32 v11 = field<s32>(bufferArray, 0x0);
            field<s32>(bufferArray, 0x8) = v8;
            if (v11 != 0) {
                s32 v12 = field<s32>(bufferArray, 0x4);
                if (v12 != 0) {
                    s32 v13 = field<s32>(bufferArray, 0x0);
                    vcall<void>(v13, 0xC, v12);
                }
            }
            s32 j = 0;
            if (mBufferNum > 0) {
                while ((s32)((u32)result >> 0x1F) == 0) {
                    cloneMaterialResult = nw::gfx::cloneMaterial(this, allocator, bufferOption);
                    if (v9 + (cloneMaterialResult.mResult >> 0x1F) == 0) {
                        nw::gfx::destroyClonedMaterial(allocator, cloneMaterialResult.mMaterial);
                        result |= (s32)0x80000000;
                    } else {
                        nw::gfx::ResMaterialData** buffersEnd = mBuffersEnd;
                        nw::gfx::ResMaterialData* material = cloneMaterialResult.mMaterial;
                        mBuffersEnd = &buffersEnd[1];
                        if (buffersEnd) *buffersEnd = material;
                    }
                    j++;
                    if (mBufferNum <= j) break;
                }
            }
        }
    }
    return result;
}

nw::gfx::CloneMaterialResult nw::gfx::cloneMaterial(nw::gfx::Material* material, nw::os::IAllocator* allocator, MaterialBufferOption bufferOption)
{
    nw::gfx::CloneMaterialResult result;
    nw::gfx::ResTextureMapper* b1040;
    nw::gfx::CloneFragmentLightingTableResult cloneFragmentLightingTableResult;
    nw::gfx::ResTextureMapper* b40;
    s32 resultCode;
    s32 componentNum;
    s32 v22;
    s32 v23;
    s32 n;
    s32 v25;
    s32 v31;
    s32 proceduralTextureMapperOffset;
    s32 sourceProceduralMapper;
    s32 fragmentShaderOffset;
    void* sourceFragmentShader;
    nw::gfx::ResMaterialData* original = material->mOriginal;
    s32 clone = vcall<s32>(allocator, 0x8, 0x2D8, 4);
    if (clone != 0) {
        nw::gfx::ResMaterialData* original2 = material->mOriginal;
        copy<6>((void*)clone, original2);
        field<s32>(clone, 0x18) = original2->mFlags;
        field<s32>(clone, 0x1C) = original2->mTextureCoordinateConfig;
        field<s32>(clone, 0x20) = field<s32>(original2, 0x20);
        memcpy((void*)(clone + 0x24), &original2->mColor, 0xE0);
        copy<5>((void*)(clone + 0x104), (u8*)original2 + 0x104);
        memcpy((void*)(clone + 0x118), (u8*)original2 + 0x118, 0x50);
        field<s32>(clone, 0x168) = original2->mTextureCoordinatorNum;
        __aeabi_vec_cctor_nocookie_nodtor((void*)(clone + 0x16C), (void*)original2->mTextureCoordinators, 0x58, 3, (void*)&copyConstruct<nw::gfx::ResTextureCoordinator>);
        copy<3>((void*)(clone + 0x274), (void*)original2->mTextureMapperOffsets);
        field<s32>(clone, 0x280) = original2->mProceduralTextureMapperOffset;
        field<s32>(clone, 0x284) = original2->mShaderOffset;
        field<s32>(clone, 0x288) = original2->mFragmentShaderOffset;
        field<s32>(clone, 0x28C) = original2->mShaderProgramIndex;
        field<s32>(clone, 0x290) = original2->mShaderParameterNum;
        field<s32>(clone, 0x294) = original2->mShaderParametersOffset;
        field<s32>(clone, 0x298) = original2->mLightSetIndex;
        field<s32>(clone, 0x29C) = original2->mFogIndex;
        field<s32>(clone, 0x2A0) = field<s32>(original2, 0x2A0);
        field<s32>(clone, 0x2A4) = field<s32>(original2, 0x2A4);
        field<s32>(clone, 0x2A8) = original2->mTextureCoordinatorsHash;
        field<s32>(clone, 0x2AC) = original2->mTextureSamplersHash;
        field<s32>(clone, 0x2B0) = original2->mTextureMappersHash;
        field<s32>(clone, 0x2B4) = original2->mMaterialColorHash;
        field<s32>(clone, 0x2B8) = original2->mRasterizationHash;
        field<s32>(clone, 0x2BC) = field<s32>(original2, 0x2BC);
        field<s32>(clone, 0x2C0) = original2->mFragmentLightingTableHash;
        field<s32>(clone, 0x2C4) = original2->mFragmentLightingTableParametersHash;
        field<s32>(clone, 0x2C8) = field<s32>(original2, 0x2C8);
        field<s32>(clone, 0x2CC) = field<s32>(original2, 0x2CC);
        field<s32>(clone, 0x2D0) = original2->mFragmentOperationHash;
        field<s32>(clone, 0x2D4) = field<s32>(original2, 0x2D4);
        field<s32>(clone, 0xC) = 0;
        field<s32>(clone, 0x284) = 0;
        field<s32>(clone, 0x290) = 0;
        field<s32>(clone, 0x294) = 0;
        field<s32>(clone, 0x274) = 0;
        field<s32>(clone, 0x278) = 0;
        field<s32>(clone, 0x27C) = 0;
        field<s32>(clone, 0x280) = 0;
        field<s32>(clone, 0x2CC) = 0;
        field<s32>(clone, 0x288) = 0;
        field<s32>(clone, 0x2BC) = 0;
        field<s32>(clone, 0x2C0) = 0;
        field<s32>(clone, 0x2C4) = 0;
        field<s32>(clone, 0x2D0) = 0;
        field<s32>(clone, 0x2B4) = 0;
        field<s32>(clone, 0x2B8) = 0;
        field<s32>(clone, 0x2A4) = 0;
        field<s32>(clone, 0x2A0) = 0;
        field<s32>(clone, 0x2C8) = 0;
        field<s32>(clone, 0x2A8) = 0;
        field<s32>(clone, 0x2B0) = 0;
        field<s32>(clone, 0x2AC) = 0;
        s32 v6 = (u16)1 & ~bufferOption;
        if (v6 != 0) {
            s32 v7 = (u16)32 & ~bufferOption;
            if (v7 != 0) {
                if (((u16)64 & ~bufferOption) == 0) goto L108;
                if ((bufferOption & (u16)0x780) == 0) goto L157;
                goto L11F;
            }
        } else {
            s32 shaderParameterNum = original->mShaderParameterNum;
            s32 parameterOffsets = 0;
            field<s32>(clone, 0x290) = shaderParameterNum;
            if (shaderParameterNum != 0) {
                s32 shaderParameterNum2 = original->mShaderParameterNum;
                s32 v9 = vcall<s32>(allocator, 0x8, shaderParameterNum2 << 2, 4);
                s32 v11 = v9;
                s32 v12 = 0;
                if (v11 != v12) {
                    s32 i = 0;
                    v11 = shaderParameterNum2;
                    v12 = 0;
                    if (v11 > v12) {
                        do {
                            i++;
                            v11 = i;
                            v12 = shaderParameterNum2;
                        } while (v11 < v12);
                    }
                }
                parameterOffsets = v9;
                if (parameterOffsets == 0) goto L150;
                field<s32>(clone, 0x294) = parameterOffsets - (clone + 0x294);
            }
            s32 shaderParameterNum3 = original->mShaderParameterNum;
            for (s32 j = 0; shaderParameterNum3 > j; j++) {
                field<s32>(parameterOffsets, j * 4) = 0;
                shaderParameterNum3 = original->mShaderParameterNum;
            }
            s32 v13 = shaderParameterNum3;
            s32 k = 0;
            if (v13 <= 0) {
                s32 v14 = (u16)32 & ~bufferOption;
                if (v14 != 0) {
                    if (((u16)64 & ~bufferOption) == 0) goto L108;
                    if ((bufferOption & (u16)0x780) == 0) goto L157;
                    goto L11F;
                }
            } else {
                do {
                    s32 shaderParametersOffset = original->mShaderParametersOffset;
                    s32 v15 = (s32)(shaderParametersOffset == 0 ? NULL : (u8*)original + shaderParametersOffset + 0x294);
                    s32 v16 = field<s32>(v15, k * 4);
                    s32 resParameter = v16 != 0 ? v16 + (v15 + (k << 2)) : v16;
                    switch ((u8)field<s32>(resParameter, 0x8)) {
                    case 0: case 1:
                        componentNum = 1;
                        break;
                    case 2:
                        componentNum = 2;
                        break;
                    case 3:
                        componentNum = 3;
                        break;
                    case 4:
                        componentNum = 4;
                        break;
                    default:
                        componentNum = 0;
                        break;
                    }
                    s32 parameter = vcall<s32>(allocator, 0x8, (componentNum << 2) + 0xC, 4);
                    if (parameter == 0) goto L150;
                    copy<4>((void*)parameter, (void*)resParameter);
                    s32 m = 0;
                    if (componentNum > 0) {
                        do {
                            f32 x17 = field<f32>(resParameter, m * 4 + 0xC);
                            s32 v21 = parameter + (m << 2);
                            m++;
                            field<f32>(v21, 0xC) = x17;
                        } while (m < componentNum);
                    }
                    if (parameter != 0) parameter = parameter - (parameterOffsets + (k << 2));
                    field<s32>(parameterOffsets, k * 4) = parameter;
                    k++;
                    v22 = original->mShaderParameterNum;
                    v23 = k;
                } while (v22 > v23);
                s32 v24 = (u16)32 & ~bufferOption;
                if (v24 != 0) {
                    if (((u16)64 & ~bufferOption) == 0) goto L108;
                    if ((bufferOption & (u16)0x780) == 0) goto L157;
                    goto L11F;
                }
            }
        }
        n = 0;
        v25 = n;
        do {
            s32 v26 = (s32)((u8*)original + n * 4);
            s32 v27 = field<s32>(v26, 0x274);
            s32 sourceMapper = v27 == 0 ? v25 : v26 + v27 + 0x274;
            b40 = (nw::gfx::ResTextureMapper*)sourceMapper;
            if (sourceMapper != 0) sourceMapper = 1;
            if (sourceMapper != 0) {
                nw::gfx::ResTextureMapper* clonedMapper = nw::gfx::cloneTextureMapper(&b40, allocator);
                nw::gfx::ResTextureMapper* resTextureMapper2 = !clonedMapper ? clonedMapper : (nw::gfx::ResTextureMapper*)1;
                if (!resTextureMapper2) goto L150;
                s32 mapperOffset = clone + (n << 2) + 0x274;
                if (clonedMapper) {
                    field<s32>(mapperOffset, 0x0) = (s32)((u8*)clonedMapper + -mapperOffset);
                } else {
                    field<s32>(mapperOffset, 0x0) = v25;
                }
            }
            n++;
            v31 = n;
        } while (v31 < 3);
        if (((u16)64 & ~bufferOption) != 0) {
            if ((bufferOption & (u16)0x780) == 0) goto L157;
            goto L11F;
        }
    L108:;
        proceduralTextureMapperOffset = original->mProceduralTextureMapperOffset;
        sourceProceduralMapper = (s32)(proceduralTextureMapperOffset == 0 ? NULL : (u8*)original + proceduralTextureMapperOffset + 0x280);
        b1040 = (nw::gfx::ResTextureMapper*)sourceProceduralMapper;
        if (sourceProceduralMapper == 0) {
            if ((bufferOption & (u16)0x780) == 0) goto L157;
        } else {
            nw::gfx::ResTextureMapper* clonedProceduralMapper = nw::gfx::cloneTextureMapper(&b1040, allocator);
            if (!clonedProceduralMapper) goto L150;
            field<s32>(clone, 0x280) = (s32)((u8*)clonedProceduralMapper + -clone - 0x280);
            if ((bufferOption & (u16)0x780) == 0) goto L157;
        }
    L11F:;
        fragmentShaderOffset = original->mFragmentShaderOffset;
        sourceFragmentShader = fragmentShaderOffset != 0 ? (void*)((u8*)original + fragmentShaderOffset + 0x288) : (void*)fragmentShaderOffset;
        if (sourceFragmentShader) {
            void* fragmentShader = (void*)vcall<s32>(allocator, 0x8, 0xF4, 4);
            if (!fragmentShader) goto L150;
            memcpy(fragmentShader, sourceFragmentShader, 0xF4);
            field<s32>(clone, 0x288) = (s32)((u8*)fragmentShader + -clone - 0x288);
            field<s32>(fragmentShader, 0x28) = 0;
            if (((u16)0x100 & ~bufferOption) == 0) {
                s32 v36 = field<s32>(sourceFragmentShader, 0x28);
                nw::gfx::ResFragmentLightingTable* resFragmentLightingTable = v36 == 0 ? NULL : (nw::gfx::ResFragmentLightingTable*)((u8*)sourceFragmentShader + v36 + 0x28);
                if (resFragmentLightingTable) {
                    cloneFragmentLightingTableResult = nw::gfx::cloneFragmentLightingTable(material, allocator, resFragmentLightingTable);
                    nw::gfx::ResFragmentLightingTable* table = cloneFragmentLightingTableResult.mTable;
                    if (table) {
                        field<s32>(fragmentShader, 0x28) = (s32)((u8*)table + -(s32)fragmentShader - 0x28);
                    } else {
                        field<s32>(fragmentShader, 0x28) = 0;
                    }
                    if ((cloneFragmentLightingTableResult.mResult & (s32)0x80000000) < 0) goto L150;
                }
            }
        }
    L157:;
        result.mMaterial = (nw::gfx::ResMaterialData*)clone;
        resultCode = 0;
        goto L154;
    L150:;
        resultCode = (s32)(s32)0x80000000;
        result.mMaterial = (nw::gfx::ResMaterialData*)clone;
    } else {
        resultCode = (s32)(s32)0x80000000;
        result.mMaterial = NULL;
    }
L154:;
    result.mResult = resultCode;
    return result;
}

void nw::gfx::destroyClonedMaterial(nw::os::IAllocator* allocator, nw::gfx::ResMaterialData* material)
{
    nw::gfx::ResTextureMapper* b101c;
    nw::gfx::ResTextureMapper* b1c;
    nw::gfx::ResMaterial resMaterial;
    resMaterial.mData = material;
    if (resMaterial.mData) {
        nw::gfx::cleanupMaterial(&resMaterial);
        nw::gfx::ResMaterialData* data = resMaterial.mData;
        s32 fragmentShaderOffset = data->mFragmentShaderOffset;
        nw::gfx::destroyClonedFragmentShader(allocator, fragmentShaderOffset != 0 ? (nw::gfx::ResFragmentShader*)((u8*)data + fragmentShaderOffset + 0x288) : NULL);
        nw::gfx::ResMaterialData* data2 = resMaterial.mData;
        s32 proceduralTextureMapperOffset = data2->mProceduralTextureMapperOffset;
        s32 proceduralTextureMapper = (s32)(proceduralTextureMapperOffset == 0 ? NULL : (u8*)data2 + proceduralTextureMapperOffset + 0x280);
        if (proceduralTextureMapper != 0) {
            b1c = proceduralTextureMapperOffset == 0 ? NULL : (nw::gfx::ResTextureMapper*)((u8*)data2 + proceduralTextureMapperOffset + 0x280);
            nw::gfx::destroyClonedTextureMapper(&b1c);
        }
        for (s32 i = 0; i < 3; i++) {
            s32 v8 = (s32)((u8*)resMaterial.mData + i * 4);
            s32 v9 = field<s32>(v8, 0x274);
            s32 textureMapper = v9 == 0 ? 0 : v9 + v8 + 0x274;
            if (textureMapper != 0) textureMapper = 1;
            if (textureMapper != 0) {
                s32 v11 = field<s32>(v8, 0x274);
                b101c = v11 == 0 ? NULL : (nw::gfx::ResTextureMapper*)(v11 + v8 + 0x274);
                nw::gfx::destroyClonedTextureMapper(&b101c);
            }
        }
        nw::gfx::ResMaterialData* data3 = resMaterial.mData;
        s32 shaderParametersOffset = data3->mShaderParametersOffset;
        if (shaderParametersOffset != 0 && (s32)((u8*)data3 + shaderParametersOffset + 0x294) != 0) {
            s32 j = 0;
            if (data3->mShaderParameterNum > 0) {
                do {
                    nw::gfx::ResMaterialData* data4 = resMaterial.mData;
                    s32 shaderParametersOffset2 = data4->mShaderParametersOffset;
                    s32 v14 = (s32)(shaderParametersOffset2 == 0 ? NULL : (u8*)data4 + shaderParametersOffset2 + 0x294) + (j << 2);
                    s32 v15 = field<s32>(v14, 0x0);
                    s32 parameter = v15 == 0 ? 0 : v15 + v14;
                    if (parameter != 0) vcall<void>(allocator, 0xC, parameter);
                    j++;
                } while (resMaterial.mData->mShaderParameterNum > j);
            }
            nw::gfx::ResMaterialData* data5 = resMaterial.mData;
            s32 shaderParametersOffset3 = data5->mShaderParametersOffset;
            s32* parameterOffsets = &data5->mShaderParametersOffset;
            if (shaderParametersOffset3 != 0) parameterOffsets = (s32*)((u8*)parameterOffsets + shaderParametersOffset3);
            if (shaderParametersOffset3 == 0) parameterOffsets = NULL;
            vcall<void>(allocator, 0xC, (s32)parameterOffsets);
        }
        vcall<void>(allocator, 0xC, (s32)resMaterial.mData);
    }
}

void nw::gfx::addMaterialMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResMaterialData* material, s32 bufferNum, MaterialBufferOption bufferOption)
{
    nw::gfx::ResTextureMapper* b1034;
    nw::gfx::ResTextureMapper* b34;
    nw::os::MemorySizeCalculator bufferCalculator;
    s32 j;
    s32 v15;
    s32 proceduralTextureMapperOffset;
    s32 proceduralTextureMapper;
    s32 fragmentShaderOffset;
    s32 fragmentShader;
    s32 componentNum;
    s32 v9;
    s32 alignment = calculator->mAlignment;
    s32 alignment2 = calculator->mAlignment;
    calculator->mSize = ((s32)(((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + alignment2) + 0x57 & ~(alignment2 - 1)) + (bufferNum << 2);
    if (bufferNum > 0) {
        s32 alignment3 = calculator->mAlignment;
        bufferCalculator.mSize = 0x2D8;
        bufferCalculator.mAlignment = alignment3;
        bufferCalculator.mMaxAlignment = alignment3;
        s32 v = (u16)1 & ~bufferOption;
        s32 v2 = 0;
        if (v != 0) {
            s32 v3 = (((u32)bufferNum >= 0) != 0);
            s32 v4 = (u16)32 & ~bufferOption;
            if (v4 != 0) {
                if (((u16)64 & ~bufferOption) == 0) goto L6E;
                if (((u16)0x780 & bufferOption) == 0) goto L10D;
                goto L7D;
            }
        } else {
            s32 shaderParameterNum = material->mShaderParameterNum;
            bufferCalculator.mSize = (bufferCalculator.mAlignment + 0x2D7 & ~(alignment3 - 1)) + (shaderParameterNum << 2);
            s32 i = 0;
            if (shaderParameterNum <= 0) {
                s32 v5 = (u16)32 & ~bufferOption;
                if (v5 != 0) {
                    if (((u16)64 & ~bufferOption) == 0) goto L6E;
                    if (((u16)0x780 & bufferOption) == 0) goto L10D;
                    goto L7D;
                }
            } else {
                s32 shaderParametersOffset = material->mShaderParametersOffset;
                do {
                    s32 v6 = (s32)(shaderParametersOffset == 0 ? (u8*)(void*)v2 : (u8*)material + shaderParametersOffset + 0x294);
                    s32 v7 = field<s32>(v6, i * 4);
                    switch ((u8)field<s32>(v7 == 0 ? v2 : v6 + (i << 2) + v7, 0x8)) {
                    case 0: case 1:
                        componentNum = 1;
                        break;
                    case 2:
                        componentNum = 2;
                        break;
                    case 3:
                        componentNum = 3;
                        break;
                    case 4:
                        componentNum = 4;
                        break;
                    default:
                        componentNum = 0;
                        break;
                    }
                    i++;
                    v9 = i;
                    bufferCalculator.mSize = (s32)((componentNum << 2) + ((s32)(bufferCalculator.mSize + bufferCalculator.mAlignment) - 1 & ~(alignment3 - 1))) + 0xC;
                } while (shaderParameterNum > v9);
                s32 v10 = (u16)32 & ~bufferOption;
                if (v10 != 0) {
                    if (((u16)64 & ~bufferOption) == 0) goto L6E;
                    if (((u16)0x780 & bufferOption) == 0) goto L10D;
                    goto L7D;
                }
            }
        }
        j = 0;
        do {
            s32 v11 = (s32)((u8*)material + j * 4);
            s32 v12 = field<s32>(v11, 0x274);
            s32 v13 = v12 == 0 ? v2 : v11 + v12 + 0x274;
            b34 = (nw::gfx::ResTextureMapper*)v13;
            if (v13 != 0) v13 = 1;
            if (v13 != 0) nw::gfx::addTextureMapperMemorySize(&b34, &bufferCalculator);
            j++;
            v15 = j;
        } while (v15 < 3);
        if (((u16)64 & ~bufferOption) != 0) {
            if (((u16)0x780 & bufferOption) == 0) goto L10D;
            goto L7D;
        }
    L6E:;
        proceduralTextureMapperOffset = material->mProceduralTextureMapperOffset;
        proceduralTextureMapper = (s32)(proceduralTextureMapperOffset == 0 ? (u8*)(void*)v2 : (u8*)material + proceduralTextureMapperOffset + 0x280);
        b1034 = (nw::gfx::ResTextureMapper*)proceduralTextureMapper;
        if (proceduralTextureMapper != 0) {
            nw::gfx::addTextureMapperMemorySize(&b1034, &bufferCalculator);
            if (((u16)0x780 & bufferOption) == 0) goto L10D;
        } else if (((u16)0x780 & bufferOption) == 0) {
            goto L10D;
        }
    L7D:;
        fragmentShaderOffset = material->mFragmentShaderOffset;
        fragmentShader = (s32)(fragmentShaderOffset == 0 ? (u8*)(void*)v2 : (u8*)material + fragmentShaderOffset + 0x288);
        if (fragmentShader != 0) {
            s32 alignment4 = bufferCalculator.mAlignment;
            bufferCalculator.mSize = (s32)((s32)(bufferCalculator.mSize + alignment4) - 1 & ~(alignment4 - 1)) + 0xF4;
            if (((u16)0x100 & ~bufferOption) == 0) {
                s32 fragmentShaderOffset2 = material->mFragmentShaderOffset;
                s32 v19 = (s32)(fragmentShaderOffset2 == 0 ? (u8*)(void*)v2 : (u8*)material + fragmentShaderOffset2 + 0x288);
                s32 v20 = field<s32>(v19, 0x28);
                s32 lightingTable = v20 == 0 ? v2 : v19 + v20 + 0x28;
                if (lightingTable != 0) {
                    s32 v22 = v20;
                    if (v22 != 0) v20 = v20 + v19 + 0x28;
                    s32 alignment5 = bufferCalculator.mAlignment;
                    u32 size = bufferCalculator.mSize;
                    if (v22 == 0) v20 = v2;
                    bufferCalculator.mSize = (s32)((s32)(size + alignment5) - 1 & ~(alignment5 - 1)) + 0x18;
                    s32 v23 = field<s32>(v20, 0x0);
                    s32 v24 = v23 == 0 ? v2 : v23 + v20;
                    if (v24 != 0) {
                        s32 alignment6 = bufferCalculator.mAlignment;
                        bufferCalculator.mSize = (s32)((s32)(((s32)(bufferCalculator.mSize + alignment6) - 1 & ~(alignment5 - 1)) + alignment6) + 0xB & ~(alignment5 - 1)) + 16;
                    }
                    s32 v25 = field<s32>(v20, 0x4);
                    s32 v26 = v25 == 0 ? v2 : v20 + v25 + 4;
                    if (v26 != 0) {
                        s32 alignment7 = bufferCalculator.mAlignment;
                        bufferCalculator.mSize = (s32)((s32)(((s32)(bufferCalculator.mSize + alignment7) - 1 & ~(alignment5 - 1)) + alignment7) + 0xB & ~(alignment5 - 1)) + 16;
                    }
                    s32 v27 = field<s32>(v20, 0x8);
                    s32 v28 = v27 == 0 ? v2 : v20 + v27 + 8;
                    if (v28 != 0) {
                        s32 alignment8 = bufferCalculator.mAlignment;
                        bufferCalculator.mSize = (s32)((s32)(((s32)(bufferCalculator.mSize + alignment8) - 1 & ~(alignment5 - 1)) + alignment8) + 0xB & ~(alignment5 - 1)) + 16;
                    }
                    s32 v29 = field<s32>(v20, 0xC);
                    s32 v30 = v29 == 0 ? v2 : v20 + v29 + 0xC;
                    if (v30 != 0) {
                        s32 alignment9 = bufferCalculator.mAlignment;
                        bufferCalculator.mSize = (s32)((s32)(((s32)(bufferCalculator.mSize + alignment9) - 1 & ~(alignment5 - 1)) + alignment9) + 0xB & ~(alignment5 - 1)) + 16;
                    }
                    s32 v31 = field<s32>(v20, 0x10);
                    s32 v32 = v31 == 0 ? v2 : v20 + v31 + 16;
                    if (v32 != 0) {
                        s32 alignment10 = bufferCalculator.mAlignment;
                        bufferCalculator.mSize = (s32)((s32)(((s32)(bufferCalculator.mSize + alignment10) - 1 & ~(alignment5 - 1)) + alignment10) + 0xB & ~(alignment5 - 1)) + 16;
                    }
                    s32 v33 = field<s32>(v20, 0x14);
                    s32 v34 = v20 + 0x14;
                    if (v33 != 0) v2 = v33 + v34;
                    if (v2 != 0) {
                        s32 alignment11 = bufferCalculator.mAlignment;
                        bufferCalculator.mSize = (s32)((s32)(((s32)(bufferCalculator.mSize + alignment11) - 1 & ~(alignment5 - 1)) + alignment11) + 0xB & ~(alignment5 - 1)) + 16;
                    }
                }
            }
        }
    L10D:;
        s32 alignment12 = bufferCalculator.mAlignment;
        s32 alignment13 = calculator->mAlignment;
        calculator->mSize = ((s32)(calculator->mSize + alignment13) - 1 & ~(alignment13 - 1)) + (((s32)(bufferCalculator.mSize + alignment12) - 1 & ~(alignment12 - 1)) * bufferNum + bufferCalculator.mMaxAlignment - alignment13);
    }
}

void nw::gfx::destroyClonedFragmentShader(nw::os::IAllocator* allocator, nw::gfx::ResFragmentShader* fragmentShader)
{
    if (!fragmentShader) return;
    s32 lightingTableOffset = fragmentShader->mLightingTableOffset;
    s32 v = 0;
    s32 lightingTable = (s32)(lightingTableOffset == 0 ? (u8*)(void*)v : (u8*)fragmentShader + lightingTableOffset + 0x28);
    if (lightingTable != 0) {
        s32 v3 = field<s32>(lightingTable, 0x0);
        s32 reflectanceR = v3 == 0 ? v : lightingTable + v3;
        if (reflectanceR != 0) {
            s32 v5 = field<s32>(lightingTable, 0x0);
            s32 v6 = v5 == 0 ? v : v5 + lightingTable;
            s32 v7 = field<s32>(v6, 0x8);
            s32 v8 = v6 + 8;
            if (v7 != 0) v8 += v7;
            if (v7 == 0) v8 = v;
            vcall<void>(allocator, 0xC, v8);
            s32 v11 = field<s32>(lightingTable, 0x0);
            vcall<void>(allocator, 0xC, v11 == 0 ? v : v11 + lightingTable);
        }
        s32 v14 = field<s32>(lightingTable, 0x4);
        s32 reflectanceG = v14 == 0 ? v : lightingTable + v14 + 4;
        if (reflectanceG != 0) {
            s32 v16 = v14 == 0 ? v : v14 + lightingTable + 4;
            s32 v17 = field<s32>(v16, 0x8);
            s32 v18 = v16 + 8;
            if (v17 != 0) v18 += v17;
            if (v17 == 0) v18 = v;
            vcall<void>(allocator, 0xC, v18);
            s32 v21 = field<s32>(lightingTable, 0x4);
            s32 v22 = lightingTable + 4;
            if (v21 != 0) v22 += v21;
            if (v21 == 0) v22 = v;
            vcall<void>(allocator, 0xC, v22);
        }
        s32 v25 = field<s32>(lightingTable, 0x8);
        s32 reflectanceB = v25 == 0 ? v : lightingTable + v25 + 8;
        if (reflectanceB != 0) {
            s32 v27 = v25 == 0 ? v : v25 + lightingTable + 8;
            s32 v28 = field<s32>(v27, 0x8);
            s32 v29 = v27 + 8;
            if (v28 != 0) v29 += v28;
            if (v28 == 0) v29 = v;
            vcall<void>(allocator, 0xC, v29);
            s32 v32 = field<s32>(lightingTable, 0x8);
            s32 v33 = lightingTable + 8;
            if (v32 != 0) v33 += v32;
            if (v32 == 0) v33 = v;
            vcall<void>(allocator, 0xC, v33);
        }
        s32 v36 = field<s32>(lightingTable, 0xC);
        s32 distribution0 = v36 == 0 ? v : lightingTable + v36 + 0xC;
        if (distribution0 != 0) {
            s32 v38 = v36 == 0 ? v : v36 + lightingTable + 0xC;
            s32 v39 = field<s32>(v38, 0x8);
            s32 v40 = v38 + 8;
            if (v39 != 0) v40 += v39;
            if (v39 == 0) v40 = v;
            vcall<void>(allocator, 0xC, v40);
            s32 v43 = field<s32>(lightingTable, 0xC);
            s32 v44 = lightingTable + 0xC;
            if (v43 != 0) v44 += v43;
            if (v43 == 0) v44 = v;
            vcall<void>(allocator, 0xC, v44);
        }
        s32 v47 = field<s32>(lightingTable, 0x10);
        s32 distribution1 = v47 == 0 ? v : lightingTable + v47 + 16;
        if (distribution1 != 0) {
            s32 v49 = v47 == 0 ? v : v47 + lightingTable + 16;
            s32 v50 = field<s32>(v49, 0x8);
            s32 v51 = v49 + 8;
            if (v50 != 0) v51 += v50;
            if (v50 == 0) v51 = v;
            vcall<void>(allocator, 0xC, v51);
            s32 v54 = field<s32>(lightingTable, 0x10);
            s32 v55 = lightingTable + 16;
            if (v54 != 0) v55 += v54;
            if (v54 == 0) v55 = v;
            vcall<void>(allocator, 0xC, v55);
        }
        s32 v58 = field<s32>(lightingTable, 0x14);
        s32 fresnel = v58 == 0 ? v : lightingTable + v58 + 0x14;
        if (fresnel != 0) {
            s32 v60 = v58 == 0 ? v : v58 + lightingTable + 0x14;
            s32 v61 = field<s32>(v60, 0x8);
            s32 v62 = v60 + 8;
            if (v61 != 0) v62 += v61;
            if (v61 == 0) v62 = v;
            vcall<void>(allocator, 0xC, v62);
            s32 v65 = field<s32>(lightingTable, 0x14);
            if (v65 != 0) v = v65 + lightingTable + 0x14;
            vcall<void>(allocator, 0xC, v);
        }
        vcall<void>(allocator, 0xC, lightingTable);
    }
    vcall<void>(allocator, 0xC, (s32)fragmentShader);
}

nw::gfx::CloneFragmentLightingTableResult nw::gfx::cloneFragmentLightingTable(nw::gfx::Material* material, nw::os::IAllocator* allocator, nw::gfx::ResFragmentLightingTable* table)
{
    nw::gfx::CloneFragmentLightingTableResult result;
    nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTableResult6;
    nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTableResult5;
    nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTableResult4;
    nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTableResult3;
    nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTableResult2;
    nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTableResult;
    s32 resultCode = 0;
    s32 clone = vcall<s32>(allocator, 0x8, 0x18, 4);
    if (clone == 0) {
        result.mResult = resultCode | (s32)0x80000000;
        result.mTable = (nw::gfx::ResFragmentLightingTable*)resultCode;
        return result;
    }
    copy<6>((void*)clone, table);
    s32 v4 = resultCode;
    field<s32>(clone, 0x0) = resultCode;
    field<s32>(clone, 0x4) = resultCode;
    field<s32>(clone, 0x8) = resultCode;
    field<s32>(clone, 0xC) = resultCode;
    field<s32>(clone, 0x10) = resultCode;
    field<s32>(clone, 0x14) = resultCode;
    s32 reflectanceROffset = table->mReflectanceROffset;
    s32 v5 = (s32)(reflectanceROffset == 0 ? (u8*)(void*)v4 : (u8*)table + reflectanceROffset);
    if (v5 != 0 && (resultCode >> 0x1F) + 1 != 0) {
        s32 reflectanceROffset2 = table->mReflectanceROffset;
        cloneLightingLookupTableResult = nw::gfx::cloneLightingLookupTable(material, allocator, reflectanceROffset2 != 0 ? (nw::gfx::ResLightingLookupTable*)((u8*)table + reflectanceROffset2) : (nw::gfx::ResLightingLookupTable*)v4);
        nw::gfx::ResLightingLookupTable* table2 = cloneLightingLookupTableResult.mTable;
        if (table2) {
            field<s32>(clone, 0x0) = (s32)((u8*)table2 + -clone);
        } else {
            field<s32>(clone, 0x0) = v4;
        }
        resultCode |= cloneLightingLookupTableResult.mResult;
    }
    s32 reflectanceGOffset = table->mReflectanceGOffset;
    s32 v8 = (s32)(reflectanceGOffset == 0 ? (u8*)(void*)v4 : (u8*)table + reflectanceGOffset + 0x4);
    if (v8 != 0 && (resultCode >> 0x1F) + 1 != 0) {
        cloneLightingLookupTableResult2 = nw::gfx::cloneLightingLookupTable(material, allocator, reflectanceGOffset != 0 ? (nw::gfx::ResLightingLookupTable*)((u8*)table + reflectanceGOffset + 0x4) : (nw::gfx::ResLightingLookupTable*)v4);
        nw::gfx::ResLightingLookupTable* table3 = cloneLightingLookupTableResult2.mTable;
        if (table3) {
            field<s32>(clone, 0x4) = (s32)((u8*)table3 + -clone - 0x4);
        } else {
            field<s32>(clone, 0x4) = v4;
        }
        resultCode |= cloneLightingLookupTableResult2.mResult;
    }
    s32 reflectanceBOffset = table->mReflectanceBOffset;
    s32 v11 = (s32)(reflectanceBOffset == 0 ? (u8*)(void*)v4 : (u8*)table + reflectanceBOffset + 0x8);
    if (v11 != 0 && (resultCode >> 0x1F) + 1 != 0) {
        cloneLightingLookupTableResult3 = nw::gfx::cloneLightingLookupTable(material, allocator, reflectanceBOffset != 0 ? (nw::gfx::ResLightingLookupTable*)((u8*)table + reflectanceBOffset + 0x8) : (nw::gfx::ResLightingLookupTable*)v4);
        nw::gfx::ResLightingLookupTable* table4 = cloneLightingLookupTableResult3.mTable;
        if (table4) {
            field<s32>(clone, 0x8) = (s32)((u8*)table4 + -clone - 0x8);
        } else {
            field<s32>(clone, 0x8) = v4;
        }
        resultCode |= cloneLightingLookupTableResult3.mResult;
    }
    s32 distribution0Offset = table->mDistribution0Offset;
    s32 v14 = (s32)(distribution0Offset == 0 ? (u8*)(void*)v4 : (u8*)table + distribution0Offset + 0xC);
    if (v14 != 0 && (resultCode >> 0x1F) + 1 != 0) {
        cloneLightingLookupTableResult4 = nw::gfx::cloneLightingLookupTable(material, allocator, distribution0Offset != 0 ? (nw::gfx::ResLightingLookupTable*)((u8*)table + distribution0Offset + 0xC) : (nw::gfx::ResLightingLookupTable*)v4);
        nw::gfx::ResLightingLookupTable* table5 = cloneLightingLookupTableResult4.mTable;
        if (table5) {
            field<s32>(clone, 0xC) = (s32)((u8*)table5 + -clone - 0xC);
        } else {
            field<s32>(clone, 0xC) = v4;
        }
        resultCode |= cloneLightingLookupTableResult4.mResult;
    }
    s32 distribution1Offset = table->mDistribution1Offset;
    s32 v17 = (s32)(distribution1Offset == 0 ? (u8*)(void*)v4 : (u8*)table + distribution1Offset + 0x10);
    if (v17 != 0 && (resultCode >> 0x1F) + 1 != 0) {
        cloneLightingLookupTableResult5 = nw::gfx::cloneLightingLookupTable(material, allocator, distribution1Offset != 0 ? (nw::gfx::ResLightingLookupTable*)((u8*)table + distribution1Offset + 0x10) : (nw::gfx::ResLightingLookupTable*)v4);
        nw::gfx::ResLightingLookupTable* table6 = cloneLightingLookupTableResult5.mTable;
        if (table6) {
            field<s32>(clone, 0x10) = (s32)((u8*)table6 + -clone - 0x10);
        } else {
            field<s32>(clone, 0x10) = v4;
        }
        resultCode |= cloneLightingLookupTableResult5.mResult;
    }
    s32 fresnelOffset = table->mFresnelOffset;
    s32 v20 = (s32)(fresnelOffset == 0 ? (u8*)(void*)v4 : (u8*)table + fresnelOffset + 0x14);
    if (v20 != 0 && (resultCode >> 0x1F) + 1 != 0) {
        cloneLightingLookupTableResult6 = nw::gfx::cloneLightingLookupTable(material, allocator, fresnelOffset != 0 ? (nw::gfx::ResLightingLookupTable*)((u8*)table + fresnelOffset + 0x14) : (nw::gfx::ResLightingLookupTable*)v4);
        nw::gfx::ResLightingLookupTable* table7 = cloneLightingLookupTableResult6.mTable;
        if (table7) {
            field<s32>(clone, 0x14) = (s32)((u8*)table7 + -clone - 0x14);
        } else {
            field<s32>(clone, 0x14) = v4;
        }
        resultCode |= cloneLightingLookupTableResult6.mResult;
    }
    result.mResult = resultCode;
    result.mTable = (nw::gfx::ResFragmentLightingTable*)clone;
    return result;
}

nw::gfx::Material* nw::gfx::Material::create(nw::gfx::ResMaterialData* original, s32 bufferNum, nw::gfx::Model* ownerModel, nw::os::IAllocator* allocator)
{
    nw::gfx::Material* material = (nw::gfx::Material*)vcall<s32>(allocator, 0x8, 0x58, 4);
    if (material) {
        new (material) nw::gfx::Material(allocator, original, bufferNum, ownerModel);
        if (((material->createBuffers(allocator) | 0) >> 0x1F) + 1 != 0) {
            material->mShaderParameter = material->getPart(cMaterialBufferOption_ShaderParameter);
            material->mShadingParameter = material->getPart(cMaterialBufferOption_ShadingParameter);
            material->mMaterialColor = material->getPart(cMaterialBufferOption_MaterialColor);
            material->mRasterization = material->getPart(cMaterialBufferOption_Rasterization);
            material->mTextureCoordinator = material->getPart(cMaterialBufferOption_TextureCoordinator);
            material->mTextureMapper = material->getPart(cMaterialBufferOption_TextureMapper);
            material->mFragmentLighting = material->getPart(cMaterialBufferOption_FragmentLighting);
            material->mFragmentLightingTable = material->getPart(cMaterialBufferOption_FragmentLightingTable);
            material->mTextureCombiner = material->getPart(cMaterialBufferOption_TextureCombiner);
            material->mAlphaTest = material->getPart(cMaterialBufferOption_AlphaTest);
            material->mFragmentOperation = material->getPart(cMaterialBufferOption_FragmentOperation);
            material->mSceneEnvironment = material->getPart(cMaterialBufferOption_SceneEnvironment);
            return material;
        }
        if (material) {
            vcall<void>(material, 0x0);
            nw::os::IAllocator* allocator2 = material->mAllocator;
            vcall<void>(allocator2, 0xC, (s32)material);
        }
    }
    return NULL;
}

void nw::gfx::addTextureMapperMemorySize(nw::gfx::ResTextureMapper** textureMapper, nw::os::MemorySizeCalculator* calculator)
{
    if ((s32)(*textureMapper)->mTypeInfo == (s32)(s32)0x80000000) {
        s32 alignment = calculator->mAlignment;
        s32 alignment2 = calculator->mAlignment;
        s32 alignment3 = calculator->mAlignment;
        calculator->mSize = (s32)((s32)(((s32)(((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + alignment2) + 0x4B & ~(alignment2 - 1)) + alignment3) + 0x1F & ~(alignment3 - 1)) + 32;
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::Model::getRuntimeTypeInfo()
{
    return &sModelTypeInfo;
}

void* __aeabi_vec_cctor_nocookie_nodtor(void* dst, void* src, s32 size, s32 num, void* copyConstructor)
{
    void* p = src;
    s32 v = num;
    if (copyConstructor) {
        void* p2 = dst;
        for (;;) {
            v--;
            if ((u32)(v + 1) < 1) break;
            ((void (*)(s32, s32))copyConstructor)((s32)p2, (s32)p);
            p2 = (u8*)p2 + size;
            p = (u8*)p + size;
        }
    }
    return dst;
}
