#pragma once

#include "Library/Sead/Heap.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002F10C0_C;
struct S_C_003DA8C0_7C;
struct S_C_003DA8C0_8C;
namespace sead { class ExpHeap; }
namespace sead { class MemBlock; }

// 0x4 bytes, as far as is known
struct S_C_003DA8C0_7C
{
    u8 unk0[0x4];
};

// What lies before every piece of memory of an ExpHeap.
// 0x10 bytes, as far as is known
class sead::MemBlock
{
public:
    sead::ListNode mListNode; // 0
    u32 mSize; // 8
    u32 mOffset; // C
};

// 0x4 bytes, as far as is known
struct S_C_003DA8C0_8C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_002F10C0_C
{
    u8 unk0[0x10];
};

// A heap whose blocks can have any size: free and used blocks lie in two lists.
// 0x94 bytes, as far as is known
class sead::ExpHeap : public C_003DA754
{
public:
    ExpHeap(const sead::SafeString& name, C_003DA754* parent, void* start, u32 size, s32 direction, bool isLockEnabled); // 0028D0E0
    ~ExpHeap(); // 002F17D8
    virtual void destroy(); // 002F1494 v0C
    virtual u32 adjust(); // 002F12C0 v10
    virtual void* tryAlloc(u32 size, s32 alignment); // 002F1590 v14
    virtual void free(void* memory); // 002F11DC v18
    virtual void* resizeFront(void* memory, u32 size); // 002F0CD0 v1C
    virtual void* resizeBack(void* memory, u32 size); // 002F0BA4 v20
    virtual void freeAll(); // 002F14E8 v24
    virtual u32 getMaxAllocatableSize(s32 alignment); // 0036EBF8 v38
    virtual bool isInclude(void* address); // 0036ED88 v3C
    virtual bool isFreeable(); // 0036EB18 v40
    void pushToFreeList_(sead::MemBlock* block); // 00109AF4
    sead::MemBlock* findFreeMemBlockFromHead_(u32 size, s32 findMode); // 0021EEC8
    sead::MemBlock* findFreeMemBlockFromTail_(u32 size, s32 alignment, s32 findMode); // 0021EF9C
    sead::MemBlock* findFreeMemBlockFromHead_(u32 size, s32 alignment, s32 findMode); // 0021F07C
    void createMaxSizeFreeMemBlock_(); // 0028D04C
    sead::MemBlock* allocFromHead_(u32 size, s32 alignment); // 002F0E58
    sead::MemBlock* allocFromTail_(u32 size); // 002F0F58
    sead::MemBlock* allocFromTail_(u32 size, s32 alignment); // 002F10C0
    void walkUseList_(); // 0036EB20
    void walkFreeList_(); // 0036EB8C
    static sead::ExpHeap* create(void* start, u32 size, const sead::SafeString& name, bool isLockEnabled); // 00108428
    static s32 compareMemBlockAddr_(sead::MemBlock* a, sead::MemBlock* b); // 002F11C8
    virtual u8* getStartAddress() { return NULL; } // never called: not in the game, v28
    virtual u8* getEndAddress() { return NULL; } // never called: not in the game, v2C
    virtual u32 getSize() { return 0; } // never called: not in the game, v30
    virtual u32 getFreeSize() { return 0; } // never called: not in the game, v34
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48

    u8 mFindMode; // 70
    u8 unk71[0x3];
    sead::ListImpl mFreeList; // 74
    s32 mFreeListOffset; // 80
    sead::ListImpl mUseList; // 84
    s32 mUseListOffset; // 90
};

namespace sead { void clearList(sead::ListImpl* list); } // 0021EF64
