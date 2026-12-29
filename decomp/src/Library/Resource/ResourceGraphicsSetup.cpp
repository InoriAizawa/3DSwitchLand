#include "Library/Resource/ResourceGraphicsSetup.hpp"

#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Memory/GfxMemoryMgrVideoMemory.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/BinaryFileFormat.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/AudioKeeperSe.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::Matrix34f* al::getSceneCameraViewMtxPtr()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit_ = al::getLiveActorKit();
    return &liveActorKit_->mSceneCameraInfo->mLookAtCamera->mMatrix;
}

nw::gfx::Skeleton* al::getModelSkeleton(nw::gfx::Model* model)
{
    nw::gfx::Model* skeletalModel = model;
    if (skeletalModel) {
        nw::ut::internal::RuntimeTypeInfo* typeInfo = skeletalModel->getRuntimeTypeInfo();
        do {
            if (typeInfo == &sSkeletalModelTypeInfo) return (nw::gfx::Skeleton*)field<s32>(skeletalModel, 0x220);
            typeInfo = typeInfo->mParent;
        } while (typeInfo);
    }
    skeletalModel = NULL;
    return (nw::gfx::Skeleton*)field<s32>(skeletalModel, 0x220);
}

bool al::isExistModelSkeleton(nw::gfx::Model* model)
{
    if (model) {
        nw::ut::internal::RuntimeTypeInfo* typeInfo = model->getRuntimeTypeInfo();
        while (typeInfo != &sSkeletalModelTypeInfo) {
            typeInfo = typeInfo->mParent;
            if (!typeInfo) return false;
        }
        if (model) {
            s32 isExist = field<s32>(model, 0x220);
            if (isExist != 0) isExist = 1;
            return isExist;
        }
    }
    return false;
}

const char* al::getResourceName(al::Resource* resource)
{
    return al::getBaseName(resource->mPath.cstr());
}

const char* al::getBaseName(const char* path)
{
    const char* separator = strrchr(path, 0x2F);
    return !separator ? path : &separator[1];
}

// Gets a file with models or shaders of the resource ready, once. Its textures and vertices go where the resource's settings say, otherwise into the video memory that has room.
bool al::setupResourceGraphicsFile(al::Resource* resource, const sead::SafeString& fileName, nw::gfx::ResGraphicsFile* shaderFile, bool isFixedModel)
{
    const char* memoryName;
    s32 allocator[2];
    s32 isSetup;
    s32 prevHeap;
    s32 blockIndex;
    nw::gfx::ResGraphicsFileData* data;
    nw::ut::BinaryBlockHeader* block;
    s32 needSize;
    if (resource->mGraphicsFile) {
        isSetup = 0;
    } else {
        sead::NarcArchiveRes* archive = resource->mArchive;
        void* fileImpl_ = archive->getFileImpl_(fileName, NULL);
        sead::Heap* heap = resource->mHeap;
        void* file = fileImpl_;
        s32 imageSize = 0;
        if (!heap) {
            prevHeap = 1;
        } else {
            prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        void* graphicsFile = operator new(4);
        if (graphicsFile) field<s32>(graphicsFile, 0x0) = (s32)file;
        resource->mGraphicsFile = (nw::gfx::ResGraphicsFile*)graphicsFile;
        s32 memoryArea = 0x10000;
        if (resource->mGraphicsInfoIter) {
            memoryName = (const char*)imageSize;
            if (resource->mGraphicsInfoIter->tryGetStringByKey(&memoryName, "Memory")) {
                if (al::isEqualString(memoryName, "FCRAM")) goto L5E;
                if (al::isEqualString(memoryName, "VRAM-A")) goto L56;
                if (al::isEqualString(memoryName, "VRAM-B")) goto L5D;
            }
        }
        blockIndex = 0;
        data = resource->mGraphicsFile->mData;
        block = (nw::ut::BinaryBlockHeader*)((u8*)data + 0x14);
        if (field<u16>(data, 0x10) > 0) {
            while ((s32)block->mKind != 0x47414D49) {
                block = nw::ut::getNextBinaryBlock((nw::ut::BinaryFileHeader*)data, block);
                blockIndex++;
                if (field<u16>(data, 0x10) <= blockIndex) goto L50;
            }
            imageSize = (s32)block->mSize - 8;
        }
    L50:;
        needSize = imageSize + 0x400;
        if ((u32)al::getVideoMemoryFreeSize(0x20000) >= (u32)needSize) goto L56;
        if ((u32)al::getVideoMemoryFreeSize(0x30000) < (u32)needSize) goto L5E;
    L5D:;
        memoryArea = 0x30000;
        goto L5E;
    L56:;
        memoryArea = 0x20000;
    L5E:;
        resource->mMemoryArea = memoryArea;
        new (allocator) al::LayoutAllocator(resource->mHeap);
        const char* baseName = al::getBaseName(resource->mPath.cstr());
        al::setupGraphicsFile(baseName, resource->mGraphicsFile, (al::LayoutAllocator*)allocator, resource->mMemoryArea, shaderFile);
        sead::Heap* heapToRestore = (sead::Heap*)prevHeap;
        if (prevHeap != 1) sHeapMgr->setCurrentHeap(heapToRestore);
        isSetup = 1;
    }
    return isSetup;
}

void al::hideModelIfShow(al::LiveActor* actor)
{
    if (!actor->mFlags.mIsHideModel) {
        if (!actor->mFlags.mIsDead && !actor->mFlags.mIsClipped) {
            al::ModelKeeper* modelKeeper = actor->mModelKeeper;
            if (modelKeeper) modelKeeper->hide();
            if (actor->mShadowKeeper) al::hideShadowKeeper(actor);
            alActorSystemFunction::removeFromExecutorDraw(actor);
        }
        actor->mFlags.mIsHideModel = true;
    }
}
