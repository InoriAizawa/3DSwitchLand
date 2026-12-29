#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Sead/DefaultGfxMemoryMgrCtrTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::DefaultGfxMemoryMgrCtr::DefaultGfxMemoryMgrCtr(sead::Heap* heap)
{
    mIsInitializing = false;
    mVramAAddress = 0;
    mHeap = heap;
    mVramBAddress = 0;
    mVertexBufferSize = 0;
    mTextureSize = 0;
    mVramAAddress = nn::gxlow::getVramStartAddress(0x20000);
    mVramBAddress = nn::gxlow::getVramStartAddress(0x30000);
    mVramAEnd = nn::gxlow::getVramEndAddress(0x20000);
    mVramBEnd = nn::gxlow::getVramEndAddress(0x30000);
}

void sead::DefaultGfxMemoryMgrCtr::free(s32 area, s32 aim, s32 id, void* memory)
{
    if (area != 0x10000) return;
    operator delete(memory);
}

void* sead::DefaultGfxMemoryMgrCtr::alloc(s32 area, s32 aim, s32 id, u32 size)
{
    s32 alignment = 128;
    switch (aim - 0x100) {
    case 0:
        alignment = 4;
        break;
    case 2: case 4: case 5:
        alignment = 16;
        break;
    case 3:
        alignment = 0xC0;
        break;
    case 1: default:
        break;
    }
    if (aim - 0x100 == 1) {
        if (area == 0x10000) return allocFromHeap(size, mHeap, alignment);
        mTextureSize += size;
    } else if (aim - 0x101 == 1) {
        if (area == 0x10000) return allocFromHeap(size, mHeap, alignment);
        mVertexBufferSize += size;
    }
    s32 address = 0;
    if (area != 0x10000) {
        if (area == 0x20000) {
            s32 vramAAddress = mVramAAddress;
            address = vramAAddress < 0 ? (vramAAddress - alignment + 1) / alignment * alignment : (vramAAddress + alignment - 1) / alignment * alignment;
            s32 vramAEnd = mVramAEnd;
            s32 v4 = -((address + size >= (u32)vramAEnd) ^ 1);
            s32 v5 = address + size - vramAEnd;
            if (-v4 - ((0 >= (u32)v5) ^ 1) >= 0) {
                mVramAAddress = address + size;
                return (void*)address;
            }
        } else {
            if (area != 0x30000) return (void*)address;
            s32 vramBAddress = mVramBAddress;
            address = vramBAddress < 0 ? (vramBAddress - alignment + 1) / alignment * alignment : (vramBAddress + alignment - 1) / alignment * alignment;
            s32 vramBEnd = mVramBEnd;
            s32 v6 = -((address + size >= (u32)vramBEnd) ^ 1);
            s32 v7 = address + size - vramBEnd;
            if (-v6 - ((0 >= (u32)v7) ^ 1) >= 0) {
                mVramBAddress = address + size;
                return (void*)address;
            }
        }
        address = 0;
        return (void*)address;
    }
    return allocFromHeap(size, mHeap, alignment);
}
