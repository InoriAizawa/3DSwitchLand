#include "Library/Nn/FndExpHeap.hpp"

#include "Library/Nn/CecMessageSize.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/List.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003A48AC[];
extern u8 data_003A48D0[];
extern bool sIsTopExpHeapsInitialized;
extern nn::fnd::List sTopExpHeaps;

s32 nn::dsp::recvData(s32 index, u16* data)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcRecvData((s32*)sDspComponent2, index, data);
}

void nn::fnd::ExpHeap::finalize()
{
    mAllocCount = 0;
    if (mHead.mSignature != 0) {
        mHead.finalize();
        mHead.mSignature = 0;
    }
}

nn::fnd::ExpHeapHead* nn::fnd::createExpHeap(nn::fnd::ExpHeapHead* head, s32 address, s32 size, s32 options)
{
    void* alignedEnd = (void*)(size + address & ~3);
    void* alignedStart = (void*)(address + 3 & ~3);
    if (alignedStart > alignedEnd || (u32)(s32)((u8*)alignedEnd + -(s32)alignedStart) < 0x14) return NULL;
    head->initialize(0x45585048, alignedStart, alignedEnd, options);
    head->mInfo.mGroupId = 0;
    head->mInfo.mFeature = 0;
    void* block = head->mStart;
    void* heapEnd = head->mEnd;
    field<u16>(block, 0x0) = 0x4652;
    field<u16>(block, 0x2) = 0;
    field<s32>(block, 0x4) = (s32)((u8*)heapEnd + -(s32)block - 0x10);
    field<s32>(block, 0x8) = 0;
    field<s32>(block, 0xC) = 0;
    head->mInfo.mFreeHead = (nn::fnd::ExpMemBlock*)block;
    head->mInfo.mFreeTail = (nn::fnd::ExpMemBlock*)block;
    head->mInfo.mUsedHead = NULL;
    head->mInfo.mUsedTail = NULL;
    return head;
}

void nn::fnd::freeToExpHeap(nn::fnd::ExpHeapHead* heap, void* memory)
{
    nn::fnd::MemRegion region;
    region.mStart = (nn::fnd::ExpMemBlock*)((u8*)memory + -((u32)(field<u16>(memory, -0xE) << 0x11) >> 0x19) - 0x10);
    region.mEnd = (s32)((u8*)memory + field<s32>(memory, -0xC));
    s32 prev = field<s32>(memory, -0x8);
    s32 next = field<s32>(memory, -0x4);
    if (prev == 0) {
        heap->mInfo.mUsedHead = (nn::fnd::ExpMemBlock*)next;
    } else {
        field<s32>(prev, 0xC) = next;
    }
    if (next == 0) {
        heap->mInfo.mUsedTail = (nn::fnd::ExpMemBlock*)prev;
    } else {
        field<s32>(next, 0x8) = prev;
    }
    heap->mInfo.recycleRegion(&region);
}

// Joins the region with the free blocks right before and behind it and puts it into the list of free blocks.
bool nn::fnd::ExpHeapInfo::recycleRegion(nn::fnd::MemRegion* region)
{
    nn::fnd::ExpMemBlock* following;
    nn::fnd::ExpMemBlock* blockStart = region->mStart;
    s32 blockEnd = region->mEnd;
    nn::fnd::ExpMemBlock* nextBlock = mFreeHead;
    nn::fnd::ExpMemBlock* previousBlock = NULL;
    if (nextBlock) {
        nn::fnd::ExpMemBlock* expMemBlock2 = blockStart;
        do {
            if (expMemBlock2 <= nextBlock) {
                if ((u32)blockEnd != (u32)(s32)nextBlock) break;
                blockEnd = (s32)((u8*)nextBlock + nextBlock->mSize + 0x10);
                nn::fnd::ExpMemBlock* prev = nextBlock->mPrev;
                nn::fnd::ExpMemBlock* next = nextBlock->mNext;
                if (!prev) {
                    mFreeHead = next;
                } else {
                    prev->mNext = next;
                }
                if (!next) {
                    mFreeTail = prev;
                    break;
                }
                next->mPrev = prev;
                break;
            }
            previousBlock = nextBlock;
            nextBlock = nextBlock->mNext;
        } while (nextBlock);
        if (previousBlock) {
            s32 previousEnd = (s32)((u8*)previousBlock + previousBlock->mSize + 0x10);
            nn::fnd::ExpMemBlock* expMemBlock3 = region->mStart;
            if ((u32)previousEnd == (u32)(s32)expMemBlock3) {
                blockStart = previousBlock;
                nn::fnd::ExpMemBlock* next2 = previousBlock->mNext;
                previousBlock = previousBlock->mPrev;
                if (!previousBlock) {
                    mFreeHead = next2;
                } else {
                    previousBlock->mNext = next2;
                }
                if (!next2) {
                    mFreeTail = previousBlock;
                } else {
                    next2->mPrev = previousBlock;
                }
            }
        }
    }
    if ((u32)(blockEnd - (s32)blockStart) < 16) return false;
    blockStart->mSignature = 0x4652;
    blockStart->mAttribute = 0;
    blockStart->mSize = blockEnd - (s32)((u8*)blockStart + 0x10);
    blockStart->mPrev = previousBlock;
    blockStart->mNext = NULL;
    if (!previousBlock) {
        following = mFreeHead;
        mFreeHead = blockStart;
    } else {
        following = previousBlock->mNext;
        previousBlock->mNext = blockStart;
    }
    blockStart->mNext = following;
    if (!following) {
        mFreeTail = blockStart;
    } else {
        following->mPrev = blockStart;
    }
    return true;
}

// Takes the heap out of the list of the heap that it lies in, or of the list of all heaps.
void nn::fnd::ExpHeapHead::finalize()
{
    nn::fnd::List* parentList = &sTopExpHeaps;
    void* parentHeap = NULL;
    for (;;) {
        parentHeap = sTopExpHeaps.getNext(parentHeap);
        if (parentHeap) {
            if ((u32)field<s32>(parentHeap, 0x18) > (u32)(s32)this || (u32)(s32)this >= (u32)field<s32>(parentHeap, 0x1C)) continue;
            break;
        }
        parentHeap = NULL;
    L15:;
        if (parentHeap) parentList = (nn::fnd::List*)((u8*)parentHeap + 0xC);
        parentList->remove(this);
        return;
    }
    nn::fnd::ExpHeapHead* innerHeap = nn::fnd::findContainHeap((nn::fnd::List*)((u8*)parentHeap + 0xC), this);
    if (!innerHeap) goto L15;
    parentHeap = innerHeap;
    goto L15;
}

void nn::fnd::ExpHeapHead::initialize(s32 signature, void* start, void* end, s32 options)
{
    mSignature = signature;
    mOptions = (u8)options;
    mStart = start;
    mEnd = end;
    mChildren.initialize(4);
    if (!sIsTopExpHeapsInitialized) {
        sTopExpHeaps.initialize(4);
        sIsTopExpHeapsInitialized = true;
    }
    nn::fnd::List* parentList = &sTopExpHeaps;
    void* parentHeap = NULL;
    for (;;) {
        parentHeap = sTopExpHeaps.getNext(parentHeap);
        if (parentHeap) {
            if ((u32)field<s32>(parentHeap, 0x18) > (u32)(s32)this || (u32)(s32)this >= (u32)field<s32>(parentHeap, 0x1C)) continue;
            break;
        }
        parentHeap = NULL;
    L26:;
        if (parentHeap) parentList = (nn::fnd::List*)((u8*)parentHeap + 0xC);
        parentList->append(this);
        return;
    }
    nn::fnd::ExpHeapHead* innerHeap = nn::fnd::findContainHeap((nn::fnd::List*)((u8*)parentHeap + 0xC), this);
    if (!innerHeap) goto L26;
    parentHeap = innerHeap;
    goto L26;
}

void nn::fnd::List::initialize(u16 nodeOffset)
{
    mHead = NULL;
    mTail = NULL;
    mCount = 0;
    mNodeOffset = nodeOffset;
}

bool nn::fnd::isValidDate(s32 year, s32 month, s32 day)
{
    s32 limitYear;
    s32 monthDays[13];
    s32 dayNum;
    s32 leapDay;
    field<s32>(monthDays, 0x30) = year >> 0x1F;
    copy<9>(monthDays, (void*)data_003A48AC);
    copy<3>((void*)((s32)monthDays + 0x24), (void*)data_003A48D0);
    nn::fnd::convertDaysToDate(&limitYear, NULL, NULL, -0x8EAC);
    s32 firstYear = limitYear;
    nn::fnd::convertDaysToDate(&limitYear, NULL, NULL, 0x10F14);
    s32 lastYear = limitYear;
    s32 v = field<s32>(monthDays, 0x30);
    if (v - (firstYear >> 0x1F) - (((u32)year >= (u32)firstYear) ^ 1) >= 0) {
        s32 v2 = field<s32>(monthDays, 0x30);
        if ((lastYear >> 0x1F) - v2 - (((u32)lastYear >= (u32)year) ^ 1) >= 0 && (u32)(month - 1) < 0xC) {
            if (month != 2) {
                dayNum = field<s32>(monthDays, month * 4 - 0x4);
            } else {
                s32 v4 = (s32)(((s64)0x51EB851F * year) >> 32);
                if (year + (((v4 >> 7) - (v4 >> 0x1F)) * (-0x19) << 4) != 0) {
                    s32 v5 = (s32)(((s64)0x51EB851F * year) >> 32);
                    s32 v6 = ((v5 >> 5) - (v5 >> 0x1F)) * (-0x19);
                    leapDay = year + (v6 << 2);
                    if (year + (v6 << 2) == 0) goto L3E;
                    if ((year & 3) != 0) {
                        leapDay = 0;
                        goto L3E;
                    }
                }
                leapDay = 1;
            L3E:;
                dayNum = leapDay + field<s32>(monthDays, 0x4);
            }
            if (day >= 1 && day <= dayNum) return true;
        }
    }
    return false;
}
