#include "Library/Memory/GfxMemoryMgrVramPosition.hpp"

#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Application.hpp"

void al::MemorySystem::savePlayerVramPosition()
{
    mGfxMemoryMgr->saveVramPosition(mPlayerVramPosition);
}

void al::GfxMemoryMgr::saveVramPosition(al::GfxVramPosition* position)
{
    position->mVramAAddress = mVramAAddress;
    position->mVramBAddress = mVramBAddress;
    position->mIsSaved = true;
}

void al::GfxMemoryMgr::useAllHeap()
{
    mCurrentHeap = mAllHeap;
}
