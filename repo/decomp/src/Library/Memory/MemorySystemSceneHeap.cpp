#include "Library/Memory/MemorySystemSceneHeap.hpp"

#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/FileLoaderLock.hpp"
#include "Raw.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// The heap for the scene's resources is only made if the last scene left none; says whether it was made.
bool al::MemorySystem::createSceneHeap(const char* stageName)
{
    s32 isResourceHeapCreated;
    if (!mSceneResourceHeap) {
        isResourceHeapCreated = 1;
        createSceneResourceHeap(stageName);
    } else {
        isResourceHeapCreated = 0;
    }
    {
        al::FileLoaderLock fileLoaderLock;
        al::createHeap(&mSceneHeap, 0, "SceneHeap", NULL, false, 1);
    }
    if (mGfxMemoryMgr->trySaveVramPosition((al::GfxVramPosition*)field<s32>(this, 0x28))) mGfxMemoryMgr->createSceneHeap();
    return isResourceHeapCreated;
}

void al::MemorySystem::freeSceneHeap(bool isFreeSceneResource)
{
    if (isFreeSceneResource) {
        sead::Heap* sceneResourceHeap = mSceneResourceHeap;
        vcall<void>(sceneResourceHeap, 0xC);
        mSceneResourceHeap = NULL;
        mGfxMemoryMgr->restoreVramPosition((al::GfxVramPosition*)field<s32>(this, 0x28));
        mGfxMemoryMgr->freeSceneHeap();
    }
    sead::Heap* sceneHeap = mSceneHeap;
    vcall<void>(sceneHeap, 0xC);
    mSceneHeap = NULL;
}
