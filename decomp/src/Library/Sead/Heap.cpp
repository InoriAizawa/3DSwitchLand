#include "Library/Sead/Heap.hpp"

#include "Library/Sead/CriticalSection.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

C_003DA754::~C_003DA754()
{

}

void C_003DA754::destruct_()
{
    sead::CriticalSection* lock = NULL;
    s32 needsLock = mFlags & 1;
    if (needsLock != 0) needsLock = 1;
    if (needsLock != 0) {
        lock = &mCriticalSection;
        mCriticalSection.lock();
    }
    dispose_(NULL, NULL);
    C_003DA754* parent = mParent;
    if (parent) {
        s32 parentNeedsLock = parent->mFlags & 1;
        if (parentNeedsLock != 0) parentNeedsLock = 1;
        sead::CriticalSection* parentLock = NULL;
        if (parentNeedsLock != 0) {
            parentLock = &parent->mCriticalSection;
            parent->mCriticalSection.lock();
        }
        ((sead::ListNode*)((u8*)this + parent->mChildrenOffset))->erase();
        parent->mChildren.mCount--;
        if (parentLock) parentLock->unlock();
    }
    if (!lock) return;
    lock->unlock();
}

void C_003DA754::dispose_(void* begin, void* end)
{
    mFlags |= 2;
    s32 disposersOffset = mDisposersOffset;
    s32 disposer = (s32)((u8*)mDisposers.mStartEnd.mNext + -disposersOffset);
    while (disposer != (s32)((u8*)this + -mDisposersOffset + 0x3C)) {
        if (field<s32>(disposer, 0x4) == 0 || (((s32)begin | (s32)end) != 0 && ((u32)(s32)begin > (u32)disposer || (u32)disposer >= (u32)(s32)end))) {
            disposer = field<s32>(disposer, disposersOffset + 0x4) - disposersOffset;
        } else {
            vcall<void>(disposer, 0x0);
            disposersOffset = mDisposersOffset;
            disposer = (s32)((u8*)mDisposers.mStartEnd.mNext + -disposersOffset);
        }
    }
    mFlags &= ~2;
}

C_003DA754::C_003DA754(const sead::SafeString& name, C_003DA754* parent, void* start, u32 size, s32 direction, bool isLockEnabled)
{
    const char* stringTop = name.mStringTop;
    mName.mStringTop = stringTop;
    mStart = (u8*)start;
    mSize = size;
    mParent = parent;
    mChildren.mStartEnd.mNext = &mChildren.mStartEnd;
    mChildren.mCount = 0;
    mChildren.mStartEnd.mPrev = &mChildren.mStartEnd;
    mChildrenOffset = -1;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mDisposers.mStartEnd.mNext = &mDisposers.mStartEnd;
    mDisposers.mCount = 0;
    mDisposers.mStartEnd.mPrev = &mDisposers.mStartEnd;
    mDisposersOffset = -1;
    mDirection = direction;
    mFlags = 4;
    if (isLockEnabled) mFlags = 5;
    sead::CriticalSection* lock = NULL;
    s32 needsLock = mFlags & 1;
    if (needsLock != 0) needsLock = 1;
    if (needsLock != 0) {
        lock = &mCriticalSection;
        mCriticalSection.lock();
    }
    mChildrenOffset = 0x34;
    mDisposersOffset = 8;
    if (parent) {
        sead::CriticalSection* parentLock = NULL;
        s32 parentNeedsLock = parent->mFlags & 1;
        if (parentNeedsLock != 0) parentNeedsLock = 1;
        if (parentNeedsLock != 0) {
            parentLock = &parent->mCriticalSection;
            parent->mCriticalSection.lock();
        }
        parent->mChildren.mStartEnd.insertFront((sead::ListNode*)((u8*)this + parent->mChildrenOffset));
        parent->mChildren.mCount++;
        if (parentLock) parentLock->unlock();
    }
    if (lock) lock->unlock();
}
