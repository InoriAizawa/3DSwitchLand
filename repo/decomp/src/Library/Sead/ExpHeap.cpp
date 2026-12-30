#include "Library/Sead/ExpHeap.hpp"

#include "Library/KeyPose/KeyPoseCurrent.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/Heap.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Puts a block into the list of free ones by its address and joins neighbors.
void sead::ExpHeap::pushToFreeList_(sead::MemBlock* block)
{
    s32 freeListOffset2;
    s32 v;
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    s32 freeListOffset = mFreeListOffset;
    for (;;) {
        v = (s32)((u8*)next + -freeListOffset);
        if (v == (s32)((u8*)this + -mFreeListOffset + 0x74)) break;
        if ((u32)v <= (u32)(s32)block) {
            next = (sead::ListNode*)field<s32>(v, freeListOffset + 0x4);
            continue;
        }
        freeListOffset2 = mFreeListOffset;
        ((sead::ListNode*)(v + freeListOffset2))->insertFront((sead::ListNode*)((u8*)block + freeListOffset2));
        mFreeList.mCount++;
    L1F:;
        s32 freeListOffset3 = mFreeListOffset;
        s32 currentBlock = (s32)((u8*)mFreeList.mStartEnd.mNext + -freeListOffset3);
        while (currentBlock != (s32)((u8*)this + -mFreeListOffset + 0x74)) {
            s32 followingBlock = field<s32>(currentBlock, freeListOffset3 + 0x4) - freeListOffset3;
            s32 blockEnd = field<s32>(currentBlock, 0x8) + (field<s32>(currentBlock, 0xC) + currentBlock) + 16;
            if (followingBlock == (s32)((u8*)this + -mFreeListOffset + 0x74)) break;
            if (blockEnd != followingBlock) {
                currentBlock = followingBlock;
            } else {
                field<s32>(currentBlock, 0x8) = field<s32>(currentBlock, 0x8) + field<s32>(followingBlock, 0xC) + field<s32>(followingBlock, 0x8) + 16;
                ((sead::ListNode*)(mFreeListOffset + followingBlock))->erase();
                mFreeList.mCount--;
            }
        }
        return;
    }
    mFreeList.mStartEnd.insertFront((sead::ListNode*)((u8*)block + mFreeListOffset));
    mFreeList.mCount++;
    goto L1F;
}

// Mode 0 takes the first that fits, 1 the smallest, 2 the largest.
sead::MemBlock* sead::ExpHeap::findFreeMemBlockFromHead_(u32 size, s32 findMode)
{
    s32 currentBlock;
    s32 foundBlock = 0;
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    s32 freeListOffset = mFreeListOffset;
    for (;;) {
        currentBlock = (s32)((u8*)next + -freeListOffset);
        if (currentBlock == (s32)((u8*)this + -mFreeListOffset + 0x74)) return (sead::MemBlock*)foundBlock;
        s32 blockSize = field<s32>(currentBlock, 0x8);
        if (size <= (u32)blockSize) {
            if (findMode == 0) break;
            if (foundBlock != 0) {
                if (findMode == 1) {
                    if ((u32)field<s32>(foundBlock, 0x8) <= (u32)blockSize) goto L1D;
                } else if (findMode != 2 || (u32)field<s32>(foundBlock, 0x8) >= (u32)blockSize) {
                    goto L1D;
                }
            }
            foundBlock = currentBlock;
        }
    L1D:;
        next = (sead::ListNode*)field<s32>(currentBlock, freeListOffset + 0x4);
    }
    return (sead::MemBlock*)currentBlock;
}

void sead::clearList(sead::ListImpl* list)
{
    sead::ListNode* next = list->mStartEnd.mNext;
    while ((s32)next != (s32)list) {
        sead::ListNode* listNode = next;
        next = next->mNext;
        listNode->mNext = NULL;
        listNode->mPrev = NULL;
    }
    list->mStartEnd.mNext = &list->mStartEnd;
    list->mCount = 0;
    list->mStartEnd.mPrev = &list->mStartEnd;
}

sead::MemBlock* sead::ExpHeap::findFreeMemBlockFromTail_(u32 size, s32 alignment, s32 findMode)
{
    s32 freeListOffset;
    s32 prevNode;
    s32 currentBlock;
    s32 foundBlock = 0;
    if (mFreeList.mCount <= 0) {
        currentBlock = 0;
    } else {
        sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
        if (!prev) return (sead::MemBlock*)foundBlock;
        currentBlock = (s32)((u8*)prev + -mFreeListOffset);
    }
    if (currentBlock != 0) {
        do {
            s32 blockSize = field<s32>(currentBlock, 0x8);
            if ((u32)blockSize >= size) {
                s32 memoryStart = (s32)(field<s32>(currentBlock, 0xC) + currentBlock + (blockSize - size)) + 16;
                if (memoryStart - (memoryStart & ~(alignment - 1)) + size <= (u32)blockSize) {
                    if (findMode == 0) {
                        foundBlock = currentBlock;
                        return (sead::MemBlock*)foundBlock;
                    }
                    if (foundBlock != 0) {
                        if (findMode == 1) {
                            if ((u32)field<s32>(foundBlock, 0x8) <= (u32)blockSize) goto L30;
                        } else if (findMode != 2 || (u32)field<s32>(foundBlock, 0x8) >= (u32)blockSize) {
                            goto L30;
                        }
                    }
                    foundBlock = currentBlock;
                }
            }
        L30:;
            freeListOffset = mFreeListOffset;
            prevNode = field<s32>(freeListOffset, currentBlock);
            if ((u32)prevNode == (u32)(s32)&mFreeList) break;
            currentBlock = prevNode - freeListOffset;
        } while (prevNode != freeListOffset);
        return (sead::MemBlock*)foundBlock;
    }
    return (sead::MemBlock*)foundBlock;
}

sead::MemBlock* sead::ExpHeap::findFreeMemBlockFromHead_(u32 size, s32 alignment, s32 findMode)
{
    s32 foundBlock = 0;
    s32 freeListOffset = mFreeListOffset;
    s32 currentBlock = (s32)((u8*)mFreeList.mStartEnd.mNext + -freeListOffset);
    for (;;) {
        if (currentBlock == (s32)((u8*)this + -mFreeListOffset + 0x74)) return (sead::MemBlock*)foundBlock;
        s32 blockSize = field<s32>(currentBlock, 0x8);
        if ((u32)blockSize >= size) {
            s32 memoryStart = field<s32>(currentBlock, 0xC) + currentBlock + 16;
            if ((memoryStart + alignment - 1 & ~(alignment - 1)) - memoryStart + size <= (u32)blockSize) {
                if (findMode == 0) break;
                if (foundBlock != 0) {
                    if (findMode == 1) {
                        if ((u32)field<s32>(foundBlock, 0x8) <= (u32)blockSize) goto L29;
                    } else if (findMode != 2 || (u32)field<s32>(foundBlock, 0x8) >= (u32)blockSize) {
                        goto L29;
                    }
                }
                foundBlock = currentBlock;
            }
        }
    L29:;
        currentBlock = field<s32>(currentBlock, freeListOffset + 0x4) - freeListOffset;
    }
    return (sead::MemBlock*)currentBlock;
}

// Makes the whole heap one free block.
void sead::ExpHeap::createMaxSizeFreeMemBlock_()
{
    u8* start;
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockEnabled = mFlags & 1;
    if (isLockEnabled != 0) isLockEnabled = 1;
    if (isLockEnabled != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    if ((u8)mDirection == 1) {
        start = (u8*)((u8*)this + 0x94);
        if ((s32)((u8*)this + 0x94) == 0) goto L16;
    } else {
        start = mStart;
        if (!start) goto L16;
    }
    field<s32>(start, 0x0) = 0;
    field<s32>(start, 0x4) = 0;
    field<s32>(start, 0x8) = 0;
    field<s32>(start, 0xC) = 0;
L16:;
    field<s32>(start, 0x8) = (s32)mSize - 0xA4;
    pushToFreeList_((sead::MemBlock*)start);
    if (!criticalSection) return;
    criticalSection->unlock();
}

sead::ExpHeap::ExpHeap(const sead::SafeString& name, C_003DA754* parent, void* start, u32 size, s32 direction, bool isLockEnabled)
    : C_003DA754(name, parent, start, size, direction, isLockEnabled)
{
    sead::CriticalSection* criticalSection = NULL;
    mFindMode = (s32)criticalSection;
    mFreeList.mStartEnd.mNext = &mFreeList.mStartEnd;
    mFreeList.mCount = (s32)criticalSection;
    mFreeListOffset = -1;
    mFreeList.mStartEnd.mPrev = &mFreeList.mStartEnd;
    mUseList.mStartEnd.mNext = &mUseList.mStartEnd;
    mUseList.mCount = (s32)criticalSection;
    mUseList.mStartEnd.mPrev = &mUseList.mStartEnd;
    mUseListOffset = -1;
    s32 isLocked = mFlags & 1;
    if (isLocked != 0) isLocked = 1;
    if (isLocked != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    mFreeListOffset = 0;
    mUseListOffset = 0;
    if (criticalSection) criticalSection->unlock();
}

void* sead::ExpHeap::resizeBack(void* memory, u32 size)
{
    s32 usedBlock;
    s32 newMemory;
    bool v = isInclude(memory);
    s32 isIncluded = v;
    if (isIncluded != 0) {
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        sead::CriticalSection* criticalSection = NULL;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        sead::ListNode* next = mUseList.mStartEnd.mNext;
        s32 useListOffset = mUseListOffset;
        for (;;) {
            usedBlock = (s32)((u8*)next + -useListOffset);
            if (usedBlock == (s32)((u8*)this + -mUseListOffset + 0x84)) {
                if (criticalSection) criticalSection->unlock();
                v = false;
                return (void*)v;
            }
            if ((u32)(field<s32>(usedBlock, 0xC) + usedBlock + 16) == (u32)(s32)memory) break;
            next = (sead::ListNode*)field<s32>(usedBlock, useListOffset + 0x4);
        }
        s32 restSize = field<s32>(usedBlock, 0x8) - size;
        if ((u32)restSize >= 16) {
            field<s32>(usedBlock, 0x8) = size;
            s32 memoryStart = field<s32>(usedBlock, 0xC) + usedBlock + 16;
            if ((s32)(memoryStart + size) != 0) {
                field<s32>(memoryStart, size) = 0;
                field<s32>(memoryStart, size + 0x4) = 0;
                field<s32>(memoryStart, size + 0x8) = 0;
                field<s32>(memoryStart, size + 0xC) = 0;
            }
            field<s32>(memoryStart, size + 0x8) = restSize - 16;
            pushToFreeList_((sead::MemBlock*)(memoryStart + size));
            newMemory = usedBlock + field<s32>(usedBlock, 0xC) + 16;
            if (!criticalSection) return (void*)newMemory;
        } else {
            newMemory = usedBlock + field<s32>(usedBlock, 0xC) + 16;
            if (!criticalSection) return (void*)newMemory;
        }
        criticalSection->unlock();
        return (void*)newMemory;
    }
    return (void*)v;
}

void* sead::ExpHeap::resizeFront(void* memory, u32 size)
{
    sead::MemBlock* memBlock;
    s32 newMemory;
    bool v = isInclude(memory);
    s32 isIncluded = v;
    if (isIncluded != 0) {
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        sead::CriticalSection* criticalSection = NULL;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 useListOffset = mUseListOffset;
        sead::ListNode* next = mUseList.mStartEnd.mNext;
        for (;;) {
            memBlock = (sead::MemBlock*)((u8*)next + -useListOffset);
            if ((u32)(s32)memBlock == (u32)(s32)((u8*)this + -mUseListOffset + 0x84)) {
                if (criticalSection) criticalSection->unlock();
                v = false;
                return (void*)v;
            }
            if ((u32)(s32)((u8*)memBlock + memBlock->mOffset + 0x10) == (u32)(s32)memory) break;
            next = (sead::ListNode*)field<s32>(memBlock, useListOffset + 0x4);
        }
        s32 restSize = memBlock->mOffset + memBlock->mSize - size;
        if ((u32)restSize >= 16) {
            if ((s32)((u8*)memBlock + restSize) != 0) {
                field<s32>(memBlock, restSize) = 0;
                field<s32>(memBlock, restSize + 0x4) = 0;
                field<s32>(memBlock, restSize + 0x8) = 0;
                field<s32>(memBlock, restSize + 0xC) = 0;
            }
            field<s32>(memBlock, restSize + 0x8) = size;
            mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock + mUseListOffset + restSize));
            mUseList.mCount++;
            ((sead::ListNode*)((u8*)memBlock + mUseListOffset))->erase();
            mUseList.mCount--;
            memBlock->mSize = restSize - 16;
            memBlock->mOffset = 0;
            pushToFreeList_(memBlock);
            newMemory = (s32)((u8*)memBlock + restSize + field<s32>(memBlock, restSize + 0xC) + 0x10);
            if (!criticalSection) return (void*)newMemory;
        } else {
            memBlock->mOffset = restSize;
            if (restSize != 0) field<s32>(memBlock, restSize + 0xC) = (s32)((u8*)memBlock + 0x1);
            newMemory = (s32)((u8*)memBlock + memBlock->mOffset + 0x10);
            if (!criticalSection) return (void*)newMemory;
        }
        criticalSection->unlock();
        return (void*)newMemory;
    }
    return (void*)v;
}

sead::MemBlock* sead::ExpHeap::allocFromHead_(u32 size, s32 alignment)
{
    sead::MemBlock* memBlock = findFreeMemBlockFromHead_(size, alignment, mFindMode);
    sead::MemBlock* memBlock2 = memBlock;
    if (memBlock2) {
        s32 memoryStart = (s32)((u8*)memBlock2 + memBlock2->mOffset + 0x10);
        s32 alignedStart = memoryStart + alignment - 1 & ~(alignment - 1);
        s32 restSize = memBlock2->mSize - (size + (alignedStart - memoryStart));
        memBlock2->mOffset = alignedStart - memoryStart;
        if (alignedStart != memoryStart) field<s32>(memBlock2, alignedStart - memoryStart + 0xC) = (s32)((u8*)memBlock2 + 0x1);
        memBlock2->mSize = size;
        ((sead::ListNode*)((u8*)memBlock2 + mFreeListOffset))->erase();
        mFreeList.mCount--;
        mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock2 + mUseListOffset));
        mUseList.mCount++;
        if ((u32)restSize <= 16) {
            if (restSize != 0) memBlock2->mSize = size + restSize;
        } else {
            s32 v5 = (s32)((u8*)memBlock2 + memBlock2->mOffset + 0x10);
            if ((s32)(v5 + size) != 0) {
                field<s32>(v5, size) = 0;
                field<s32>(v5, size + 0x4) = 0;
                field<s32>(v5, size + 0x8) = 0;
                field<s32>(v5, size + 0xC) = 0;
            }
            field<s32>(v5, size + 0x8) = restSize - 16;
            pushToFreeList_((sead::MemBlock*)(v5 + size));
        }
        memBlock = memBlock2;
    }
    return memBlock;
}

sead::MemBlock* sead::ExpHeap::allocFromTail_(u32 size)
{
    s32 currentBlock;
    u8 findMode = mFindMode;
    s32 foundBlock = 0;
    s32 v2 = foundBlock;
    if (mFreeList.mCount <= 0) {
        currentBlock = 0;
    } else {
        sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
        if (!prev) goto L2C;
        currentBlock = (s32)((u8*)prev + -mFreeListOffset);
    }
    if (currentBlock == 0) return NULL;
    for (;;) {
        s32 blockSize = field<s32>(currentBlock, 0x8);
        if (size <= (u32)blockSize) {
            if (findMode == 0) break;
            if (foundBlock != 0) {
                if (findMode == 1) {
                    if ((u32)field<s32>(foundBlock, 0x8) <= (u32)blockSize) goto L26;
                } else if (findMode != 2 || (u32)field<s32>(foundBlock, 0x8) >= (u32)blockSize) {
                    goto L26;
                }
            }
            foundBlock = currentBlock;
        }
    L26:;
        s32 freeListOffset = mFreeListOffset;
        s32 prevNode = field<s32>(freeListOffset, currentBlock);
        if ((u32)prevNode == (u32)(s32)&mFreeList) goto L2C;
        currentBlock = prevNode - freeListOffset;
        if (prevNode == freeListOffset) goto L2C;
    }
    foundBlock = currentBlock;
L2C:;
    if (foundBlock != 0) {
        s32 restSize = field<s32>(foundBlock, 0x8) - size;
        if ((u32)restSize <= 16) {
            ((sead::ListNode*)(mFreeListOffset + foundBlock))->erase();
            mFreeList.mCount--;
            mUseList.mStartEnd.insertFront((sead::ListNode*)(mUseListOffset + foundBlock));
            mUseList.mCount++;
            return (sead::MemBlock*)foundBlock;
        }
        field<s32>(foundBlock, 0x8) = restSize - 16;
        s32 memoryStart = field<s32>(foundBlock, 0xC) + foundBlock + 16;
        s32 v9 = memoryStart + restSize - 16;
        if (memoryStart + restSize - 16 != 0) {
            field<s32>(v9, 0x0) = v2;
            field<s32>(v9, 0x4) = v2;
            field<s32>(v9, 0x8) = v2;
            field<s32>(v9, 0xC) = v2;
        }
        field<s32>(v9, 0x8) = size;
        mUseList.mStartEnd.insertFront((sead::ListNode*)(mUseListOffset + v9));
        mUseList.mCount++;
        return (sead::MemBlock*)v9;
    }
    return NULL;
}

sead::MemBlock* sead::ExpHeap::allocFromTail_(u32 size, s32 alignment)
{
    sead::MemBlock* memBlock = findFreeMemBlockFromTail_(size, alignment, mFindMode);
    sead::MemBlock* memBlock2 = memBlock;
    if (memBlock2) {
        u32 size2 = memBlock2->mSize;
        s32 memoryOffset = (s32)memBlock2->mOffset + 16;
        s32 memoryStart = (s32)((u8*)memBlock2 + size2 - size + memoryOffset);
        s32 usedSize = memoryStart - (memoryStart & ~(alignment - 1)) + size;
        if (size2 - usedSize <= 16) {
            memBlock2->mOffset = size2 - usedSize;
            if ((s32)(size2 - usedSize) != 0) field<s32>(memBlock2, size2 - usedSize + 0xC) = (s32)((u8*)memBlock2 + 0x1);
            memBlock2->mSize = usedSize;
            ((sead::ListNode*)((u8*)memBlock2 + mFreeListOffset))->erase();
            mFreeList.mCount--;
            mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock2 + mUseListOffset));
            mUseList.mCount++;
            return memBlock2;
        }
        s32 restSize = (s32)(size2 - usedSize) - 16;
        memBlock2->mSize = restSize;
        s32 v6 = (s32)((u8*)memBlock2 + memoryOffset + restSize);
        if ((s32)((u8*)memBlock2 + memoryOffset + restSize) != 0) {
            field<s32>(v6, 0x0) = 0;
            field<s32>(v6, 0x4) = 0;
            field<s32>(v6, 0x8) = 0;
            field<s32>(v6, 0xC) = 0;
        }
        field<s32>(v6, 0x8) = usedSize;
        mUseList.mStartEnd.insertFront((sead::ListNode*)(mUseListOffset + v6));
        mUseList.mCount++;
        memBlock = (sead::MemBlock*)v6;
    }
    return memBlock;
}

s32 sead::ExpHeap::compareMemBlockAddr_(sead::MemBlock* a, sead::MemBlock* b)
{
    return (s32)((u8*)a + -(s32)b) >= 0 ? 1 : -1;
}

void sead::ExpHeap::free(void* memory)
{
    if (!memory) return;
    s32 isIncluded = isInclude(memory);
    if (isIncluded != 0) {
        u32 flags = mFlags;
        if ((s32)(flags & 2) == 0) {
            s32 isLockEnabled = flags & 1;
            if (isLockEnabled != 0) isLockEnabled = 1;
            sead::CriticalSection* criticalSection = NULL;
            if (isLockEnabled != 0) {
                criticalSection = &mCriticalSection;
                mCriticalSection.lock();
            }
            s32 v6 = field<s32>(memory, -0x4);
            sead::MemBlock* memBlock = (v6 & 1) != 0 ? (sead::MemBlock*)(v6 - 1) : (sead::MemBlock*)((u8*)memory + -0x10);
            if (!memBlock) {
                walkUseList_();
                walkFreeList_();
                if (!criticalSection) return;
            } else {
                ((sead::ListNode*)((u8*)memBlock + mUseListOffset))->erase();
                mUseList.mCount--;
                memBlock->mSize += memBlock->mOffset;
                memBlock->mOffset = 0;
                pushToFreeList_(memBlock);
                if (!criticalSection) return;
            }
            criticalSection->unlock();
        }
    }
}

u32 sead::ExpHeap::adjust()
{
    u32 size;
    u32 size2;
    s32 firstFreeBlock;
    s32 lastFreeBlock;
    s32 lastUsedBlock;
    s32 firstUsedBlock;
    C_003DA754* c_003DA754 = mParent;
    if (!c_003DA754) {
        size = mSize;
    } else {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 useListOffset = mUseListOffset;
        if ((u8)mDirection == 1) {
            insertionSortList(&mUseList, useListOffset, (void*)&sead::ExpHeap::compareMemBlockAddr_);
            if (mFreeList.mCount > 0) {
                sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
                if (prev) {
                    lastFreeBlock = (s32)((u8*)prev + -mFreeListOffset);
                    goto L2A;
                }
            }
            lastFreeBlock = 0;
        L2A:;
            if (mUseList.mCount > 0) {
                sead::ListNode* prev2 = mUseList.mStartEnd.mPrev;
                if (prev2) {
                    lastUsedBlock = (s32)((u8*)prev2 + -mUseListOffset);
                    goto L33;
                }
            }
            lastUsedBlock = 0;
        L33:;
            if ((u32)lastFreeBlock > (u32)lastUsedBlock && lastFreeBlock != 0) {
                size2 = lastFreeBlock - (s32)mStart;
                ((sead::ListNode*)(lastFreeBlock + mFreeListOffset))->erase();
                mFreeList.mCount--;
                C_003DA754* parent = mParent;
                if (parent->resizeBack(mStart, size2)) {
                    mSize = size2;
                    goto L6D;
                }
            }
        } else {
            insertionSortList(&mUseList, useListOffset, (void*)&sead::ExpHeap::compareMemBlockAddr_);
            if (mFreeList.mCount > 0) {
                sead::ListNode* next = mFreeList.mStartEnd.mNext;
                if (next) {
                    firstFreeBlock = (s32)((u8*)next + -mFreeListOffset);
                    goto L4A;
                }
            }
            firstFreeBlock = 0;
        L4A:;
            if (mUseList.mCount > 0) {
                sead::ListNode* next2 = mUseList.mStartEnd.mNext;
                if (next2) {
                    firstUsedBlock = (s32)((u8*)next2 + -mUseListOffset);
                    goto L53;
                }
            }
            firstUsedBlock = 0;
        L53:;
            if ((u32)firstFreeBlock < (u32)firstUsedBlock && firstFreeBlock != 0) {
                size2 = (s32)(mSize - (field<s32>(firstFreeBlock, 0xC) + field<s32>(firstFreeBlock, 0x8))) - 16;
                ((sead::ListNode*)(firstFreeBlock + mFreeListOffset))->erase();
                mFreeList.mCount--;
                C_003DA754* parent2 = mParent;
                void* p = parent2->resizeFront(mStart, size2);
                if (p) {
                    mStart = (u8*)p;
                    mSize = size2;
                    goto L6D;
                }
            }
        }
        size2 = mSize;
    L6D:;
        if (criticalSection) criticalSection->unlock();
        size = size2;
    }
    return size;
}

void sead::ExpHeap::destroy()
{
    C_003DA754* parent = mParent;
    u8* start = mStart;
    this->~ExpHeap();
    if (parent && parent->isFreeable()) parent->free(start);
}

void sead::ExpHeap::freeAll()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockEnabled = mFlags & 1;
    if (isLockEnabled != 0) isLockEnabled = 1;
    if (isLockEnabled != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    if (!isInclude(sHeapMgr)) {
        dispose_(NULL, NULL);
        sead::clearList(&mUseList);
        sead::clearList(&mFreeList);
        createMaxSizeFreeMemBlock_();
        if (!criticalSection) return;
    } else if (!criticalSection) {
        return;
    }
    criticalSection->unlock();
    return;
}

void* sead::ExpHeap::tryAlloc(u32 size, s32 alignment)
{
    s32 b38[5];
    sead::MemBlock* memBlock;
    s32 memory;
    void* allocFailedCallback = NULL;
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    if (sHeapMgr2) {
        allocFailedCallback = sHeapMgr2->mAllocFailedCallback;
        if (allocFailedCallback) {
            field<s32>(b38, 0x0) = (s32)this;
            field<s32>(b38, 0x4) = size;
            field<s32>(b38, 0x8) = alignment;
        }
    }
    u32 size2 = mSize;
    if (size < 4) size = 4;
    if (size2 > size) {
        s32 absoluteAlignment = alignment <= 0 ? -alignment : alignment;
        s32 v2 = absoluteAlignment & absoluteAlignment - 1;
        if (v2 == 0) {
            s32 alignedSize = (s32)size + 3 & ~3;
            s32 isLockEnabled = mFlags & 1;
            if (isLockEnabled != 0) isLockEnabled = 1;
            sead::CriticalSection* criticalSection = NULL;
            if (isLockEnabled != 0) {
                criticalSection = &mCriticalSection;
                mCriticalSection.lock();
            }
            s32 signedAlignment = mDirection * alignment;
            if (allocFailedCallback) {
                field<s32>(b38, 0xC) = alignedSize;
                field<s32>(b38, 0x10) = signedAlignment;
            }
            if (signedAlignment < 0) {
                if (-signedAlignment > 4) {
                    memBlock = allocFromTail_(alignedSize, -signedAlignment);
                } else {
                    memBlock = allocFromTail_(alignedSize);
                }
            } else if (signedAlignment > 4) {
                memBlock = allocFromHead_(alignedSize, signedAlignment);
            } else {
                sead::MemBlock* memBlock2 = findFreeMemBlockFromHead_(alignedSize, mFindMode);
                if (!memBlock2) {
                    memory = 0;
                    goto L84;
                }
                s32 v12 = (s32)((u8*)memBlock2 + memBlock2->mOffset + 0x10);
                u32 size3 = memBlock2->mSize;
                memBlock2->mSize = alignedSize;
                ((sead::ListNode*)((u8*)memBlock2 + mFreeListOffset))->erase();
                mFreeList.mCount--;
                mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock2 + mUseListOffset));
                mUseList.mCount++;
                if (size3 - alignedSize <= 16) {
                    if ((s32)(size3 - alignedSize) != 0) memBlock2->mSize = alignedSize + (size3 - alignedSize);
                } else {
                    if (v12 + alignedSize != 0) {
                        field<s32>(v12, alignedSize) = 0;
                        field<s32>(v12, alignedSize + 0x4) = 0;
                        field<s32>(v12, alignedSize + 0x8) = 0;
                        field<s32>(v12, alignedSize + 0xC) = 0;
                    }
                    field<s32>(v12, alignedSize + 0x8) = (s32)(size3 - alignedSize) - 16;
                    pushToFreeList_((sead::MemBlock*)(v12 + alignedSize));
                }
                memBlock = memBlock2;
            }
            memory = 0;
            if (memBlock) {
                memory = (s32)((u8*)memBlock + memBlock->mOffset + 0x10);
                goto L8B;
            }
        L84:;
            if (allocFailedCallback) vcall<void>(allocFailedCallback, 0x0, (s32)b38);
        L8B:;
            if (criticalSection) criticalSection->unlock();
            return (void*)memory;
        }
        if (!allocFailedCallback) return NULL;
    } else if (!allocFailedCallback) {
        return NULL;
    }
    field<s32>(b38, 0xC) = size;
    field<s32>(b38, 0x10) = alignment;
    vcall<void>(allocFailedCallback, 0x0, (s32)b38);
    return NULL;
}

sead::ExpHeap::~ExpHeap()
{
    destruct_();
}

bool sead::ExpHeap::isFreeable()
{
    return true;
}

// Only looks at each block: what a debug build printed is gone.
void sead::ExpHeap::walkUseList_()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockEnabled = mFlags & 1;
    if (isLockEnabled != 0) isLockEnabled = 1;
    if (isLockEnabled != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    s32 useListOffset = mUseListOffset;
    sead::ListNode* next = mUseList.mStartEnd.mNext;
    for (;;) {
        s32 currentBlock = (s32)((u8*)next + -useListOffset);
        if (currentBlock == (s32)((u8*)this + -mUseListOffset + 0x84)) break;
        next = (sead::ListNode*)field<s32>(currentBlock, useListOffset + 0x4);
    }
    if (!criticalSection) return;
    criticalSection->unlock();
}

// Only looks at each block: what a debug build printed is gone.
void sead::ExpHeap::walkFreeList_()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockEnabled = mFlags & 1;
    if (isLockEnabled != 0) isLockEnabled = 1;
    if (isLockEnabled != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    s32 freeListOffset = mFreeListOffset;
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    for (;;) {
        s32 currentBlock = (s32)((u8*)next + -freeListOffset);
        if (currentBlock == (s32)((u8*)this + -mFreeListOffset + 0x74)) break;
        next = (sead::ListNode*)field<s32>(currentBlock, freeListOffset + 0x4);
    }
    if (!criticalSection) return;
    criticalSection->unlock();
}

u32 sead::ExpHeap::getMaxAllocatableSize(s32 alignment)
{
    sead::MemBlock* memBlock;
    s32 currentBlock;
    s32 absoluteAlignment = alignment <= 0 ? -alignment : alignment;
    s32 v2 = absoluteAlignment & absoluteAlignment - 1;
    if (v2 == 0) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockEnabled = mFlags & 1;
        if (isLockEnabled != 0) isLockEnabled = 1;
        if (isLockEnabled != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 signedAlignment = mDirection * alignment;
        if (signedAlignment < 0) {
            if (-signedAlignment > 4) {
                memBlock = findFreeMemBlockFromTail_(4, -signedAlignment, 2);
            } else {
                memBlock = NULL;
                if (mFreeList.mCount <= 0) {
                    currentBlock = 0;
                } else {
                    sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
                    if (!prev) goto L57;
                    currentBlock = (s32)((u8*)prev + -mFreeListOffset);
                }
                if (currentBlock == 0) goto L5F;
                for (;;) {
                    s32 blockSize = field<s32>(currentBlock, 0x8);
                    if (4 <= (u32)blockSize) {
                        if (2 == 0) break;
                        if (memBlock) {
                            if (2 == 1) {
                                if (memBlock->mSize <= (u32)blockSize) goto L4C;
                            } else if (memBlock->mSize >= (u32)blockSize) {
                                goto L4C;
                            }
                        }
                        memBlock = (sead::MemBlock*)currentBlock;
                    }
                L4C:;
                    s32 freeListOffset = mFreeListOffset;
                    s32 prevNode = field<s32>(freeListOffset, currentBlock);
                    if ((u32)prevNode == (u32)(s32)&mFreeList) goto L57;
                    currentBlock = prevNode - freeListOffset;
                    if (prevNode == freeListOffset) goto L57;
                }
                memBlock = (sead::MemBlock*)currentBlock;
            }
        } else if (signedAlignment > 4) {
            memBlock = findFreeMemBlockFromHead_(4, signedAlignment, 2);
        } else {
            memBlock = findFreeMemBlockFromHead_(4, 2);
        }
    L57:;
        if (memBlock) {
            u32 size = memBlock->mSize;
            if (criticalSection) criticalSection->unlock();
            return size;
        }
    L5F:;
        if (criticalSection) criticalSection->unlock();
    }
    return 0;
}

bool sead::ExpHeap::isInclude(void* address)
{
    u8* end;
    u8* start = mStart;
    u32 size = mSize;
    if ((u8)mDirection == 1) {
        u8* p = start;
        start = &start[148];
        end = &p[size];
    } else {
        end = &start[size - 148];
    }
    return (u32)address < (u32)start || (u32)end <= (u32)address ? 0 : 1;
}
