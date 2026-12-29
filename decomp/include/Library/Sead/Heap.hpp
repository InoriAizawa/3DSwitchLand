#pragma once

#include "Library/Sead/CriticalSection.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class C_003DA754;
struct S_0028B69C_;
struct S_0028B69C_0;
struct S_0028B69C_2C;

// 0x8 bytes, as far as is known
struct S_0028B69C_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0028B69C_2C
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
struct S_0028B69C_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// sead::Heap, the parent of all heaps: it has child heaps, and destroys what was made in it when it goes.
// 0x70 bytes, as far as is known
class C_003DA754 : public sead::IDisposer
{
public:
    C_003DA754(const sead::SafeString& name, C_003DA754* parent, void* start, u32 size, s32 direction, bool isLockEnabled); // 0028B69C
    ~C_003DA754(); // 0021EDF8
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void destroy() {} // v0C
    virtual u32 adjust() { return 0; } // v10
    virtual void* tryAlloc(u32 size, s32 alignment) { return NULL; } // v14
    virtual void free(void* memory) {} // v18
    virtual void* resizeFront(void* memory, u32 size) { return NULL; } // v1C
    virtual void* resizeBack(void* memory, u32 size) { return NULL; } // v20
    virtual void freeAll() {} // v24
    virtual u8* getStartAddress() { return NULL; } // v28
    virtual u8* getEndAddress() { return NULL; } // v2C
    virtual u32 getSize() { return 0; } // v30
    virtual u32 getFreeSize() { return 0; } // v34
    virtual u32 getMaxAllocatableSize(s32 alignment) { return 0; } // v38
    virtual bool isInclude(void* address) { return false; } // v3C
    virtual bool isFreeable() { return false; } // v40
    virtual s32 vf44() { return 0; } // v44
    virtual s32 vf48() { return 0; } // v48
    void destruct_(); // 0021EE18
    void dispose_(void* begin, void* end); // 0022031C

    sead::SafeString mName; // 10
    u8* mStart; // 18
    u32 mSize; // 1C
    C_003DA754* mParent; // 20
    sead::ListImpl mChildren; // 24
    s32 mChildrenOffset; // 30
    sead::ListNode mListNode; // 34
    sead::ListImpl mDisposers; // 3C
    s32 mDisposersOffset; // 48
    s8 mDirection; // 4C
    u8 unk4D[0x3];
    sead::CriticalSection mCriticalSection; // 50
    u32 mFlags; // 6C
};
