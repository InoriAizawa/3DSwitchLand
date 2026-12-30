sead::TaskMgr::TaskMgr(const sead::TaskMgrInitializeArg& arg)
    : mMethodTreeNode(NULL)
{
    mParentFramework = arg.mParentFramework;
    mPrepareThread = NULL;
    mNullFaderTask = NULL;
    mPrepareList.mStartEnd.mNext = &mPrepareList.mStartEnd;
    mPrepareList.mCount = 0;
    mPrepareList.mStartEnd.mPrev = &mPrepareList.mStartEnd;
    mUnusedList0.mStartEnd.mNext = &mUnusedList0.mStartEnd;
    mUnusedList0.mCount = 0;
    mUnusedList0.mStartEnd.mPrev = &mUnusedList0.mStartEnd;
    mActiveList.mStartEnd.mNext = &mActiveList.mStartEnd;
    mActiveList.mCount = 0;
    mActiveList.mStartEnd.mPrev = &mActiveList.mStartEnd;
    mUnusedList1.mStartEnd.mNext = &mUnusedList1.mStartEnd;
    mUnusedList1.mCount = 0;
    mUnusedList1.mStartEnd.mPrev = &mUnusedList1.mStartEnd;
    mUnusedList2.mStartEnd.mNext = &mUnusedList2.mStartEnd;
    mUnusedList2.mCount = 0;
    mUnusedList2.mStartEnd.mPrev = &mUnusedList2.mStartEnd;
    mDestroyableList.mStartEnd.mNext = &mDestroyableList.mStartEnd;
    mDestroyableList.mCount = 0;
    mDestroyableList.mStartEnd.mPrev = &mDestroyableList.mStartEnd;
    mHeapArray.mPrimaryHeapIndex = 0;
    field<s32>(this, 0x80) = 0;
    mMaxCreateQueueSize = arg.mCreateQueueSize;
    mInitializeArg = arg;
    mMethodTreeNode.mName.mStringTop = "";
    mRootTask = NULL;
    s32 i = 0;
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 > 0) {
        do {
            sead::Heap* heap = ::create(0, "sead::TaskMgr", (u32)sRootHeapNum > (u32)i ? sRootHeaps[i] : NULL, 1, false);
            s32 v6 = (s32)((u8*)this + i * 4);
            i++;
            field<s32>(v6, 0x70) = (s32)heap;
        } while (i < sRootHeapNum2);
    }
    createSystemObjects_();
    memcpy(&mRootTaskCreateArg, arg.mRootTaskCreateArg, 0x70);
    mRootTask = NULL;
    mRootTaskCreateArg.mTag = 1;
    mRootTaskCreateArg.mCreatedTask = &mRootTask;
    mRootTaskCreateArg.mFader = NULL;
    ((sead::CriticalSection*)this)->lock();
    sead::FaderTaskBase* fader = mRootTaskCreateArg.mFader;
    if (!fader) {
        requestCreateTask(mRootTaskCreateArg, NULL);
        ((sead::CriticalSection*)this)->unlock();
    } else {
        fader->requestCreateTask(mRootTaskCreateArg);
        ((sead::CriticalSection*)this)->unlock();
    }
}
