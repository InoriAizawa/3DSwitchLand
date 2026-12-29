#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"

#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/LiveActor/ActorLightSend.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResMeshNodeVisibility.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s8 data_003F1A58;

void al::setActorLightByType(const ActorLightType& lightType)
{
    ActorLightType b8;
    b8 = lightType;
    al::setDefaultActorLight(b8);
}

void al::ExecutorActorModelDrawModelCache::createDrawers()
{
    s32 meshNum4;
    mCaches = (al::ModelDrawCache**)operator new[](mMaxCacheNum << 2);
    s32 cacheIndex = 0;
    if (mMaxCacheNum > 0) {
        do {
            void* cache = operator new(0xC);
            if (cache) {
                field<s32>(cache, 0x0) = 0;
                field<s32>(cache, 0x4) = 0;
                field<s32>(cache, 0x8) = 0;
            }
            mCaches[cacheIndex] = (al::ModelDrawCache*)cache;
            al::CommandListCache* commandListCache = new al::CommandListCache(0x40000, 8, data_003F1A58, true);
            al::ModelDrawCache* caches = mCaches[cacheIndex];
            cacheIndex++;
            caches->mCommandListCache = commandListCache;
        } while (mMaxCacheNum > cacheIndex);
    }
    s32 meshCount = mResModel->mMeshNum;
    mMeshNum = meshCount;
    void* p4 = operator new[](meshCount << 2);
    mMeshIndices = (s32*)p4;
    s32 meshNum2 = mMeshNum;
    if (meshNum2 > 0) {
        s32 v7 = meshNum2 & 1;
        s32 v8 = v7;
        s32 fillIndex = 0;
        if (v8 == 1) field<s32>(p4, 0x0) = fillIndex;
        s32 meshNum3 = mMeshNum;
        if (v8 == 1) fillIndex = 1;
        if (meshNum3 > v7) {
            do {
                v7 += 2;
                mMeshIndices[fillIndex] = fillIndex;
                mMeshIndices[fillIndex + 1] = fillIndex + 1;
                fillIndex += 2;
            } while (mMeshNum > v7);
        }
    }
    s32 i = 0;
    if (mMeshNum - 1 > 0) {
        do {
            meshNum4 = mMeshNum;
            s32 nextIndex = i + 1;
            while (meshNum4 > nextIndex) {
                nw::gfx::ResModel* resModel = mResModel;
                s32* meshIndices = mMeshIndices;
                s32 meshesOffset = resModel->mMeshesOffset;
                s32 meshIndices2 = meshIndices[i];
                s32 meshIndices3 = meshIndices[nextIndex];
                s32 v11 = (s32)(meshesOffset != 0 ? (u8*)resModel + meshesOffset + 0xB8 : NULL);
                s32 v12 = field<s32>(v11, meshIndices2 * 4);
                s32 v13 = (s32)(meshesOffset != 0 ? (u8*)resModel + meshesOffset + 0xB8 : NULL);
                s32 v14 = field<s32>(v13, meshIndices3 * 4);
                nw::gfx::ResMesh* resMesh = (nw::gfx::ResMesh*)(v13 + (meshIndices3 << 2));
                if (v14 != 0) resMesh = (nw::gfx::ResMesh*)((u8*)resMesh + v14);
                nw::gfx::Model* model = mModel;
                if (v14 == 0) resMesh = NULL;
                bool isDrawnAfter = nw::gfx::isMeshDrawnAfter(v12 != 0 ? (nw::gfx::ResMesh*)(v11 + (meshIndices2 << 2) + v12) : NULL, resMesh, resModel, model);
                if (isDrawnAfter) {
                    s32* meshIndices4 = mMeshIndices;
                    s32 meshIndices42 = meshIndices4[i];
                    meshIndices4[i] = meshIndices4[nextIndex];
                    mMeshIndices[nextIndex] = meshIndices42;
                }
                meshNum4 = mMeshNum;
                nextIndex++;
            }
            i++;
        } while (meshNum4 - 1 > i);
    }
}

void al::ExecutorActorModelDrawModelCache::removeModel(nw::gfx::Model* model)
{
    al::ModelDrawCache* caches2;
    s32 cacheNum = mCacheNum;
    s32 cacheIndex = cacheNum - 1;
    if (cacheIndex >= 0) {
        al::ModelDrawCache** caches = mCaches;
        for (;;) {
            caches2 = caches[cacheIndex];
            if (caches2->mModel == model) break;
            cacheIndex--;
            if (cacheIndex < 0) return;
        }
        if (cacheNum > cacheIndex) {
            s32 v2 = (cacheNum << 2) - 4;
            s32 v3 = field<s32>(caches, v2);
            field<s32>(caches, v2) = (s32)caches2;
            mCaches[cacheIndex] = (al::ModelDrawCache*)v3;
        }
        mCacheNum--;
    }
}

void al::ExecutorActorModelDrawModelCache::addModelNum()
{
    mMaxCacheNum++;
}

void al::ExecutorActorModelDrawModelCache::addModel(nw::gfx::Model* model, al::ActorLightCtrl* lightCtrl, al::ActorMaterialCtrl* materialCtrl)
{
    al::ModelDrawCache* caches22;
    nw::gfx::Model* model2;
    s32 cacheNum = mCacheNum;
    s32 i = 0;
    if (cacheNum > 0) {
        al::ModelDrawCache** caches = mCaches;
        do {
            if (caches[i]->mModel == model) return;
            i++;
        } while (cacheNum > i);
    }
    s32 maxCacheNum = mMaxCacheNum;
    s32 cacheIndex = cacheNum;
    if (maxCacheNum > cacheIndex) {
        al::ModelDrawCache** caches2 = mCaches;
        for (;;) {
            caches22 = caches2[cacheIndex];
            model2 = caches22->mModel;
            if (model2 == model) break;
            if (model2) {
                cacheIndex++;
                if (maxCacheNum > cacheIndex) continue;
                return;
            }
            caches22->mLightCtrl = lightCtrl;
            caches22->mModel = model;
            sGraphics->lockDrawContext();
            clearBoundTextures();
            sLookupTableAbsRegister = 0;
            sLookupTableInputRegister = 0;
            sLookupTableScaleRegister = 0;
            caches22->mCommandListCache->beginRecord();
            recordModel(caches22);
            caches22->mCommandListCache->endRecord();
            sGraphics->unlockDrawContext();
        L1E:;
            mCacheNum++;
            return;
        }
        if (cacheNum >= cacheIndex) goto L1E;
        al::ModelDrawCache* caches23 = caches2[cacheNum];
        caches2[cacheNum] = caches22;
        mCaches[cacheIndex] = caches23;
        goto L1E;
    }
}

al::ExecutorActorModelDrawModelCache::ExecutorActorModelDrawModelCache(const char* name)
    : al::ExecutorActorModelDrawBase(name)
{
    mMaxCacheNum = 0;
    mCacheNum = 0;
    mCaches = NULL;
    mMeshNum = 0;
    mMeshIndices = NULL;
}

al::ExecutorActorModelDrawModelCache::~ExecutorActorModelDrawModelCache()
{
    for (s32 i = 0; mMaxCacheNum > i; i++) {
        al::CommandListCache* commandListCache = mCaches[i]->mCommandListCache;
        if (commandListCache) {
            commandListCache->~CommandListCache();
            operator delete(commandListCache);
        }
    }
}

void al::setDefaultActorLight(const ActorLightType& lightType)
{
    ActorLightType b10;
    if (al::getLightDirector()) {
        b10 = lightType;
        al::getLightDirector()->setDefaultLight(b10);
    }
}

void al::LightDirector::setLightParam(al::LightParam* param)
{
    setLight(param);
}

// Makes the actor's light the one that is drawn with; false if no light area gives it one.
bool al::ActorLightCtrl::setLight()
{
    al::LightDirector* lightDirector2;
    al::LightParam* currentLight;
    s32 areaLight;
    if (field<s32>(this, 0x4) == 1) {
        al::getLightDirector()->setBlackLight();
    } else {
        ActorLightType lightType = mLightType;
        if (lightType == cActorLightType_Terrain || lightType == cActorLightType_TerrainConst5) {
            al::LightDirector* lightDirector = al::getLightDirector();
            lightDirector->setLightParam(&mMapLight->mLight);
        } else {
            areaLight = (s32)mAreaLight;
            if (areaLight == 0) return areaLight;
            if (!mPreviousLight) {
                lightDirector2 = al::getLightDirector();
                currentLight = lightType == cActorLightType_Player ? (al::LightParam*)(areaLight + 8) : lightType == cActorLightType_Chara ? (al::LightParam*)(areaLight + 0x68) : (al::LightParam*)(areaLight + 0xC8);
            } else {
                lightDirector2 = al::getLightDirector();
                currentLight = mCurrentLight;
            }
            lightDirector2->setLightParam(currentLight);
        }
    }
    areaLight = 1;
    return areaLight;
}

// Like setLight, and writes the light into the command list at once.
void al::ActorLightCtrl::setAndSendLight()
{
    if (field<s32>(this, 0x4) == 1) {
        al::getLightDirector()->setBlackLight();
        al::getLightDirector()->sendLight();
        return;
    }
    ActorLightType lightType = mLightType;
    if (lightType == cActorLightType_Terrain || lightType == cActorLightType_TerrainConst5) {
        al::LightDirector* lightDirector = al::getLightDirector();
        lightDirector->setLightParam(&mMapLight->mLight);
        al::getLightDirector()->sendLight();
        return;
    }
    al::AreaLight* areaLight = mAreaLight;
    if (!areaLight) return;
    if (!mPreviousLight) {
        al::getLightDirector()->setLightParam(lightType == cActorLightType_Player ? &areaLight->mPlayerLight : lightType == cActorLightType_Chara ? &areaLight->mCharaLight : &areaLight->mObjLight);
        al::getLightDirector()->sendLight();
        return;
    }
    al::LightDirector* lightDirector2 = al::getLightDirector();
    lightDirector2->setLightParam(mCurrentLight);
    al::getLightDirector()->sendLight();
}

// Records the commands that draw a model's visible meshes, in the order of mMeshIndices, so that meshes with the same material follow each other.
void al::ExecutorActorModelDrawModelCache::recordModel(al::ModelDrawCache* cache)
{
    s32 lastModel[2];
    nw::gfx::ResMesh* resMesh;
    nw::gfx::ResShape* resShape;
    s32 v30;
    s32 resMaterial;
    nw::gfx::ResMeshNodeVisibility* meshVisibility;
    nw::gfx::Material* materialsBegin;
    al::ActorLightCtrl* lightCtrl;
    field<s32>(lastModel, 0x0) = 0;
    const char* lastMaterialName = NULL;
    for (s32 meshIndex = 0; mMeshNum > meshIndex; meshIndex++) {
        nw::gfx::Model* model = cache->mModel;
        s32* meshOffsetsBegin = model->mMeshOffsetsBegin;
        if (meshOffsetsBegin == model->mMeshOffsetsEnd) {
            nw::gfx::ResTransformNode* resource = model->mResource;
            s32 v2 = field<s32>(resource, 0xB8);
            meshOffsetsBegin = v2 != 0 ? (s32*)((u8*)resource + v2 + 0xB8) : NULL;
        }
        nw::gfx::ResModel* resModel = mResModel;
        s32* p2 = &meshOffsetsBegin[mMeshIndices[meshIndex]];
        s32 p22 = *p2;
        if (p22 != 0) resMesh = (nw::gfx::ResMesh*)((u8*)p2 + p22);
        s32 materialsOffset = resModel->mMaterialsOffset;
        if (p22 == 0) resMesh = NULL;
        s32 materialIndex = resMesh->mMaterialIndex;
        s32 v3 = (s32)(materialsOffset != 0 ? (u8*)resModel + materialsOffset + 0xC0 : NULL);
        if (v3 == 0) {
            resMaterial = 0;
        } else {
            s32 v5 = v3 + (materialIndex << 4);
            s32 v6 = field<s32>(v5, 0x28);
            resMaterial = v6 != 0 ? v6 + v5 + 0x28 : 0;
        }
        s32 shapesOffset = resModel->mShapesOffset;
        s32 v7 = (s32)(shapesOffset != 0 ? (u8*)resModel + shapesOffset + 0xC8 : NULL) + (resMesh->mShapeIndex << 2);
        s32 v8 = field<s32>(v7, 0x0);
        if (v8 != 0) resShape = (nw::gfx::ResShape*)(v8 + v7);
        s16 meshVisibilityIndex = resMesh->mMeshVisibilityIndex;
        nw::gfx::Model* model2 = cache->mModel;
        if (v8 == 0) resShape = NULL;
        if (meshVisibilityIndex >= 0) {
            nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin = model2->mMeshNodeVisibilitiesBegin;
            if (meshNodeVisibilitiesBegin != model2->mMeshNodeVisibilitiesEnd) {
                meshVisibility = &meshNodeVisibilitiesBegin[meshVisibilityIndex];
            } else {
                nw::gfx::ResTransformNode* resource2 = model2->mResource;
                s32 v9 = field<s32>(resource2, 0xD0);
                meshVisibility = v9 != 0 ? (nw::gfx::ResMeshNodeVisibility*)((u8*)resource2 + v9 + 0xD0) : NULL;
                if (meshVisibility) {
                    nw::gfx::ResMeshNodeVisibility* resMeshNodeVisibility2 = &meshVisibility[meshVisibilityIndex * 2];
                    s32 v10 = field<s32>(resMeshNodeVisibility2, 0x28);
                    meshVisibility = v10 == 0 ? NULL : (nw::gfx::ResMeshNodeVisibility*)((u8*)resMeshNodeVisibility2 + v10 + 0x28);
                }
            }
            if (!meshVisibility->mIsVisible || !resMesh->mIsVisible) goto L8C;
        } else if (!resMesh->mIsVisible) {
            goto L8C;
        }
        if (lastMaterialName) {
            s32 v11 = field<s32>(resMaterial, 0xC);
            bool isSameMaterial = al::isEqualString(lastMaterialName, v11 != 0 ? (const char*)(v11 + resMaterial + 0xC) : NULL);
            if (isSameMaterial) goto L80;
        }
        materialsBegin = cache->mModel->mMaterialsBegin[resMesh->mMaterialIndex];
        nw::gfx::sendMaterialFog(materialsBegin, true);
        lightCtrl = cache->mLightCtrl;
        if (!lightCtrl) {
            s32* lightTypePtr = mLightTypePtr;
            if (!lightTypePtr) {
                lightTypePtr = mListLightTypePtr;
                if (!lightTypePtr) goto L70;
            }
            al::setActorLightByType(*(ActorLightType*)lightTypePtr);
        } else {
            lightCtrl->setLight();
            if (cache->mLightCtrl->mLightType != cActorLightType_Terrain) nw::gfx::sendLightConstantColor(materialsBegin);
        }
    L70:;
        nw::gfx::sendMaterialColorsWithLight(materialsBegin);
        nw::gfx::sendMaterialWithShader(NULL, mRenderContext->mShaderContext, cache->mModel->mMaterialsBegin[resMesh->mMaterialIndex]);
        nw::gfx::sendMeshShaderMode(mRenderContext->mShaderContext, resMesh, resShape);
    L80:;
        nw::gfx::drawMesh(resMesh, cache->mModel, mRenderContext->mShaderContext, (nw::gfx::Model**)lastModel, true);
        v30 = field<s32>(resMaterial, 0xC);
        lastMaterialName = v30 != 0 ? (const char*)(v30 + resMaterial + 0xC) : NULL;
    L8C:;
    }
}

void al::ExecutorActorModelDrawModelCache::draw()
{
    u32* sCommandPointer3;
    s32 i;
    if (mCacheNum <= 0) return;
    sGraphics->lockDrawContext();
    for (i = 0; mCacheNum > i; i++) {
        al::ActorLightCtrl* lightCtrl = mCaches[i]->mLightCtrl;
        if (!lightCtrl) {
            s32* lightTypePtr = mLightTypePtr;
            if (lightTypePtr) al::sendActorLightByType(*(ActorLightType*)lightTypePtr);
        } else {
            lightCtrl->setAndSendLight();
        }
        nw::gfx::Model* model = mCaches[i]->mModel;
        if (!model) {
            if ((sIdentityMtx34Guard & 1) != 0) goto L66;
        } else {
            nw::ut::internal::RuntimeTypeInfo* parent = model->getRuntimeTypeInfo();
            for (;;) {
                nw::ut::internal::RuntimeTypeInfo* runtimeTypeInfo6 = parent;
                if (runtimeTypeInfo6 == &sSkeletalModelTypeInfo) break;
                parent = parent->mParent;
                if (!parent) {
                    if ((sIdentityMtx34Guard & 1) != 0) goto L66;
                    goto L61;
                }
            }
            if (model) {
                if ((1 & ~field<s32>(field<s32>(field<s32>(model, 0x220), 0x8), 0x28)) != 0) {
                    if ((sIdentityMtx34Guard & 1) != 0 || !__cxa_guard_acquire(&sIdentityMtx34Guard)) goto L66;
                    goto L4F;
                }
                u32* sCommandPointer2 = sCommandPointer;
                sCommandPointer2[1] = 0xF02C0;
                *sCommandPointer2 = (s32)(s32)0x80000000;
                nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer2[2], model->mWorldMatrix.m[0], 0xBF02C1);
                sCommandPointer = &sCommandPointer[16];
                goto L71;
            }
            if ((sIdentityMtx34Guard & 1) != 0) goto L66;
        }
    L61:;
        if (!__cxa_guard_acquire(&sIdentityMtx34Guard)) goto L66;
    L4F:;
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
    L66:;
        sCommandPointer3 = sCommandPointer;
        sCommandPointer3[1] = 0xF02C0;
        *sCommandPointer3 = (s32)(s32)0x80000000;
        nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer3[2], sIdentityMtx34.m[0], 0xBF02C1);
        sCommandPointer = &sCommandPointer[16];
    L71:;
        u32* sCommandPointer4 = sCommandPointer;
        sCommandPointer4[1] = 0xF02C0;
        *sCommandPointer4 = (s32)(s32)0x80000003;
        nw::gfx::writeUniform3x4WithHeader((f32*)&sCommandPointer4[2], model->mNormalMtx.m[0], 0xBF02C1);
        sCommandPointer = &sCommandPointer[16];
        mCaches[i]->mCommandListCache->use();
    }
    sGraphics->unlockDrawContext();
}
