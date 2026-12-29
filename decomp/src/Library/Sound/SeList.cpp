#include "Library/Sound/SoundDirector.hpp"

#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeList.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::SeList::SeList(al::SoundDirector* soundDirector, s32 maxNum)
{
    mSoundDirector = soundDirector;
    mFreeNodes.mPtrNum = 0;
    mFreeNodes.mPtrNumMax = 0;
    mFreeNodes.mPtrs = NULL;
    mPlayingList.mNext = &mPlayingList;
    mPlayingNum = 0;
    mDummySe = NULL;
    mPlayingList.mPrev = &mPlayingList;
    sead::allocatePtrArrayBuffer(&mFreeNodes, maxNum, NULL, 4);
    for (s32 i = 0; i < maxNum; i++) {
        void* p2 = operator new(16);
        if (p2) {
            field<s32>(p2, 0x0) = 0;
            field<s32>(p2, 0x4) = 0;
            field<s32>(p2, 0x8) = 0;
            field<s32>(p2, 0xC) = 0;
        }
        field<s32>(p2, 0x8) = (s32)new al::Se(4);
        s32 ptrNum = mFreeNodes.mPtrNum;
        if (ptrNum < mFreeNodes.mPtrNumMax) {
            mFreeNodes.mPtrs[ptrNum] = p2;
            mFreeNodes.mPtrNum++;
        }
    }
    mDummySe = new al::Se(4);
}

al::SeList::~SeList()
{
    void** ptrs = mFreeNodes.mPtrs;
    void** end = &ptrs[mFreeNodes.mPtrNum];
    while (ptrs != end) {
        al::Se* se = (al::Se*)field<s32>(*ptrs, 0x8);
        if (!se->isFree()) mSoundDirector->removeSound(se);
        ptrs = &ptrs[1];
    }
}

void al::SoundDirector::removeSound(al::Se* se)
{
    sead::ListNode* listNode = se ? &se->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mSoundNum--;
    }
}
