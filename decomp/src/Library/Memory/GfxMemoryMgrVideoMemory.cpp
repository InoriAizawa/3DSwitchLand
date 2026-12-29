#include "Library/Memory/GfxMemoryMgrVideoMemory.hpp"

#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

s32 al::getVideoMemoryFreeSize(s32 area)
{
    u32 vramAEnd;
    u32 vramAAddress;
    s32 freeSize;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::GfxMemoryMgr* gfxMemoryMgr = systemKit->mMemorySystem->mGfxMemoryMgr;
    if (area == 0x20000) {
        vramAEnd = gfxMemoryMgr->mVramAEnd;
        vramAAddress = gfxMemoryMgr->mVramAAddress;
    } else {
        if (area != 0x30000) {
            freeSize = 0;
            return freeSize;
        }
        vramAEnd = gfxMemoryMgr->mVramBEnd;
        vramAAddress = gfxMemoryMgr->mVramBAddress;
    }
    freeSize = vramAEnd - vramAAddress;
    return freeSize;
}
