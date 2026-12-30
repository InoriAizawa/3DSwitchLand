#include "Library/Memory/MemorySystemPlayerHeap.hpp"

#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::GfxMemoryMgr::freeSceneHeap()
{
    sead::Heap* sceneHeap = mSceneHeap;
    vcall<void>(sceneHeap, 0xC);
    mSceneHeap = NULL;
    mCurrentHeap = mAllHeap;
}

void al::MemorySystem::freePlayerHeap()
{
    sead::Heap* playerHeap = mPlayerHeap;
    vcall<void>(playerHeap, 0x24);
    mGfxMemoryMgr->useAllHeap();
    mGfxMemoryMgr->restoreVramPosition(mPlayerVramPosition);
}
