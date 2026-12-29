#pragma once

#include "Library/Sead/Heap.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FrameHeap; }

// A heap that only gives memory from its two ends and takes everything back at once; its own 0x78 bytes lie at the start or the end of its memory.
// 0x78 bytes, as far as is known
class sead::FrameHeap : public C_003DA754
{
public:
    FrameHeap();
    ~FrameHeap(); // 002F3388
    virtual void destroy(); // 002F30B0 v0C
    virtual u32 adjust(); // 002F2F94 v10
    virtual void* tryAlloc(u32 size, s32 alignment); // 002F3194 v14
    virtual void free(void* memory); // 002F2F90 v18
    virtual void* resizeFront(void* memory, u32 size); // 002F2F88 v1C
    virtual void* resizeBack(void* memory, u32 size); // 002F2F80 v20
    virtual void freeAll(); // 002F3104 v24
    virtual u8* getStartAddress(); // 0036F304 v28
    virtual u8* getEndAddress(); // 0036F2F4 v2C
    virtual u32 getMaxAllocatableSize(s32 alignment); // 0036F30C v38
    virtual bool isInclude(void* address); // 0036F394 v3C
    virtual bool isFreeable(); // 0036F2EC v40
    static sead::Heap* create(u32 size, const sead::SafeString& name, sead::Heap* parent, s32 direction, bool isLockEnabled); // 00105EBC
    virtual u32 getSize() { return 0; } // never called: not in the game, v30
    virtual u32 getFreeSize() { return 0; } // never called: not in the game, v34
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48

    u8* mHeadPtr; // 70
    u8* mTailPtr; // 74
};
