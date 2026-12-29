#include "Library/Nw/FrameHeapState.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nw::ut::FrameHeap::restoreState(s32 tag)
{
    s32 isRestored;
    nw::ut::FrameHeapState* states = mStates;
    if (tag != 0) {
        if (!states) goto L12;
        while (states->mTag != tag) {
            states = states->mPrevious;
            if (!states) goto L12;
        }
    }
    if (states) {
        void* savedHead = states->mHead;
        void* oldHead = mHead;
        void* oldTail = mTail;
        mHead = savedHead;
        mTail = states->mTail;
        mStates = states->mPrevious;
        fillFreed(savedHead, (s32)((u8*)oldHead + -(s32)savedHead));
        fillFreed(oldTail, (s32)((u8*)mTail + -(s32)oldTail));
        isRestored = 1;
        return isRestored;
    }
L12:;
    isRestored = 0;
    return isRestored;
}

bool nw::ut::FrameHeap::saveState(s32 tag)
{
    s32 isSaved;
    void* oldHead = mHead;
    s32 state = (s32)((u8*)oldHead + 0x3) & ~3;
    s32 stateEnd = state + 16;
    if ((u32)stateEnd > (u32)(s32)mTail) {
        state = 0;
    } else {
        fillAllocated(oldHead, stateEnd - (s32)oldHead);
        mHead = (void*)stateEnd;
    }
    if (state == 0) {
        isSaved = 0;
    } else {
        field<s32>(state, 0x8) = 0;
        field<s32>(state, 0x4) = (s32)oldHead;
        field<s32>(state, 0x0) = tag;
        field<s32>(state, 0xC) = 0;
        isSaved = 1;
        field<s32>(state, 0x8) = (s32)mTail;
        field<s32>(state, 0xC) = (s32)mStates;
        mStates = (nw::ut::FrameHeapState*)state;
    }
    return isSaved;
}

// Takes memory from the head, or from the tail if the alignment is negative.
void* nw::ut::FrameHeap::alloc(s32 size, s32 alignment)
{
    void* block;
    if (size == 0) size = 1;
    s32 alignedSize = size + 3 & ~3;
    if (alignment < 0) {
        void* tail = mTail;
        block = (void*)((s32)((u8*)tail + -alignedSize) & ~(-alignment - 1));
        if (block >= mHead) {
            fillAllocated(block, (s32)((u8*)tail + -(s32)block));
            mTail = block;
            return block;
        }
    } else {
        void* head = mHead;
        block = (void*)((s32)((u8*)head + alignment - 0x1) & ~(alignment - 1));
        s32 blockEnd = (s32)((u8*)block + alignedSize);
        if ((u32)blockEnd <= (u32)(s32)mTail) {
            fillAllocated(head, blockEnd - (s32)head);
            mHead = (void*)blockEnd;
            return block;
        }
    }
    block = NULL;
    return block;
}
