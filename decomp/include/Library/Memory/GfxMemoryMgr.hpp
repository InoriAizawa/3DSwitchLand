#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace al { class GfxMemoryMgr; }
namespace al { class GfxVramPosition; }

// Gives the graphics library its memory: video memory is only ever used up, main memory comes from heaps.
// 0x28 bytes
class al::GfxMemoryMgr
{
public:
    GfxMemoryMgr(u32 heapSize); // 00103CDC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual void* alloc(s32 area, s32 aim, s32 id, u32 size); // 001DDBD4 v04
    virtual void free(s32 area, s32 aim, s32 id, void* memory); // 001DDB3C v08
    static void useSceneHeap(); // 001DDB50
    static void useSystemHeap(); // 001DDB74
    bool trySaveVramPosition(al::GfxVramPosition* position); // 001DDB98
    void saveVramPosition(al::GfxVramPosition* position); // 0024F1E0
    void clearCurrentHeap(); // 001DDBC8
    void useAllHeap(); // 0024F1FC
    void createSceneHeap(); // 0024F2E0
    void freeSceneHeap(); // 0024F260
    void restoreVramPosition(al::GfxVramPosition* position); // 0024F2BC

    u8 unk4; // 4
    u8 unk5[0x3];
    sead::Heap* mCurrentHeap; // 8
    sead::Heap* mAllHeap; // C
    sead::Heap* mSystemHeap; // 10
    sead::Heap* mSceneHeap; // 14
    u32 mVramAAddress; // 18
    u32 mVramBAddress; // 1C
    u32 mVramAEnd; // 20
    u32 mVramBEnd; // 24
};
