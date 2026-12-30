#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Application.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::GfxMemoryMgr::GfxMemoryMgr(u32 heapSize)
{
    unk4 = 0;
    mCurrentHeap = NULL;
    mAllHeap = NULL;
    mSystemHeap = NULL;
    mSceneHeap = NULL;
    mVramAAddress = 0;
    mVramBAddress = 0;
    mAllHeap = create(heapSize, "GfxFcramHeapAll", NULL, 1, false);
    mSystemHeap = create(0x1000, "GfxFcramHeapSystem", mAllHeap, 1, false);
    mCurrentHeap = mAllHeap;
    mVramAAddress = nn::gxlow::getVramStartAddress(0x20000);
    mVramBAddress = nn::gxlow::getVramStartAddress(0x30000);
    mVramAEnd = nn::gxlow::getVramEndAddress(0x20000);
    mVramBEnd = nn::gxlow::getVramEndAddress(0x30000);
}

void al::GfxMemoryMgr::free(s32 area, s32 aim, s32 id, void* memory)
{
    if (area != 0x10000) return;
    operator delete(memory);
}

void al::GfxMemoryMgr::useSceneHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::GfxMemoryMgr* gfxMemoryMgr = systemKit->mMemorySystem->mGfxMemoryMgr;
    gfxMemoryMgr->mCurrentHeap = gfxMemoryMgr->mSceneHeap;
}

void al::GfxMemoryMgr::useSystemHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::GfxMemoryMgr* gfxMemoryMgr = systemKit->mMemorySystem->mGfxMemoryMgr;
    gfxMemoryMgr->mCurrentHeap = gfxMemoryMgr->mSystemHeap;
}

bool al::GfxMemoryMgr::trySaveVramPosition(al::GfxVramPosition* position)
{
    s32 isSaved;
    if (position->mIsSaved) {
        isSaved = 0;
    } else {
        position->mVramAAddress = mVramAAddress;
        position->mVramBAddress = mVramBAddress;
        isSaved = 1;
        position->mIsSaved = true;
    }
    return isSaved;
}

void al::GfxMemoryMgr::clearCurrentHeap()
{
    mCurrentHeap = NULL;
}

void* al::GfxMemoryMgr::alloc(s32 area, s32 aim, s32 id, u32 size)
{
    s32 alignment = getGfxMemoryAlignment(aim);
    s32 address = 0;
    if (area == 0x10000) return allocFromHeap(size, mCurrentHeap, alignment);
    if (area == 0x20000) {
        s32 alignedAddress = ((s32)(mVramAAddress + alignment) - 1) / (u32)alignment * alignment;
        u32 vramAEnd = mVramAEnd;
        s32 v5 = -((alignedAddress + size >= vramAEnd) ^ 1);
        s32 v6 = alignedAddress + size - vramAEnd;
        if (-v5 - ((0 >= (u32)v6) ^ 1) >= 0) {
            mVramAAddress = alignedAddress + size;
            return (void*)alignedAddress;
        }
    } else {
        if (area != 0x30000) return (void*)address;
        address = ((s32)(mVramBAddress + alignment) - 1) / (u32)alignment * alignment;
        u32 vramBEnd = mVramBEnd;
        s32 v7 = -((address + size >= vramBEnd) ^ 1);
        s32 v8 = address + size - vramBEnd;
        if (-v7 - ((0 >= (u32)v8) ^ 1) >= 0) {
            mVramBAddress = address + size;
            return (void*)address;
        }
    }
    address = 0;
    return (void*)address;
}
