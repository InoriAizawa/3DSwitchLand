sead::FaderTaskBase::FaderTaskBase(sead::TaskConstructArg* arg, const char* name)
    : sead::TaskBase(*arg, name), mMethodTreeNode(NULL), mCalcCoreNode(NULL)
{
    mMode = cFaderMode_None;
    mNextTask = NULL;
    s32 createdFunction = data_003A8700;
    s32 createdAdjustment = data_003A8704;
    mCreatedSlot.mListNode.mPrev = NULL;
    mCreatedSlot.mListNode.mNext = NULL;
    mCreatedSlot.mListData = &mCreatedSlot;
    mCreatedSlot.mList = NULL;
    s32* delegate = &mCreatedSlot.mDelegateBuffer[0];
    mCreatedSlot.mDelegate = NULL;
    mCreatedSlot.mIsConnected = false;
    if (!mCreatedSlot.mDelegateBuffer) {
        delegate = NULL;
    } else {
        *delegate = (s32)data_003DAB80;
        delegate[1] = (s32)this;
        delegate[2] = createdFunction;
        delegate[3] = createdAdjustment;
    }
    mCreatedSlot.mDelegate = delegate;
    mState = cFaderState_None;
    mCreatedTask = NULL;
    mFrame = 0;
    mFadeOutEndFrame = 0x1E;
    mWaitEndFrame = 0x1F;
    mFadeInEndFrame = 0x3D;
    mIsTaskReady = false;
    mFadeRate = 0.0f;
    mMethodTreeNode.mName.mStringTop = name;
    mMethodTreeNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mMethodTreeNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mMethodTreeNode, 3);
    mMethodTreeNode.mPauseFlag = 3;
    mMethodTreeNode.unlock();
    s32 calcAdjustment = data_003A870C;
    s32 calcFunction = data_003A8708;
    mMethodTreeNode.lock();
    if (&mMethodTreeNode.mDelegate) {
        field<s32>(this, 0x150) = (s32)data_003DA97C;
        mMethodTreeNode.mDelegate.mFunctionAdjustment = calcAdjustment;
        mMethodTreeNode.mDelegate.mObject = this;
        mMethodTreeNode.mDelegate.mFunction = calcFunction;
    }
    mMethodTreeNode.unlock();
    if (name) mMethodTreeNode.mName.mStringTop = name;
    s32 calcCoreFunction = data_003A8710;
    s32 calcCoreAdjustment = data_003A8714;
    mCalcCoreNode.lock();
    if (&mCalcCoreNode.mDelegate) {
        field<s32>(this, 0x1A0) = (s32)data_003DA97C;
        mCalcCoreNode.mDelegate.mFunctionAdjustment = calcCoreAdjustment;
        mCalcCoreNode.mDelegate.mObject = this;
        mCalcCoreNode.mDelegate.mFunction = calcCoreFunction;
    }
    mCalcCoreNode.unlock();
    mCalcCoreNode.mName.mStringTop = "calcCore_";
}
