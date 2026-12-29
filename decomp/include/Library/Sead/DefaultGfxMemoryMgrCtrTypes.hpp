#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class DefaultGfxMemoryMgrCtr; }

// 0x24 bytes
class sead::DefaultGfxMemoryMgrCtr
{
public:
    DefaultGfxMemoryMgrCtr(sead::Heap* heap); // 00104DD0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual void* alloc(s32 area, s32 aim, s32 id, u32 size); // 002E24D8 v04
    virtual void free(s32 area, s32 aim, s32 id, void* memory); // 002E24C4 v08

    bool mIsInitializing; // 4
    u8 unk5[0x3];
    sead::Heap* mHeap; // 8
    s32 mVramAAddress; // C
    s32 mVramBAddress; // 10
    s32 mVramAEnd; // 14
    s32 mVramBEnd; // 18
    s32 mVertexBufferSize; // 1C
    s32 mTextureSize; // 20
};
