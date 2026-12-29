sead::TaskCtrStereo::TaskCtrStereo(const sead::TaskConstructArg& arg, const char* name)
    : sead::TaskCtr(arg, name), mTopRightDrawNode(NULL)
{
    mTopRightDrawNode.mName.mStringTop = (const char*)data_003A27E4;
    mTopRightDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mTopRightDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mTopRightDrawNode, 3);
    mTopRightDrawNode.mPauseFlag = 3;
    mTopRightDrawNode.unlock();
    f32 x13 = data_003A27D4;
    f32 x14 = data_003A27D8;
    mTopRightDrawNode.lock();
    if (&mTopRightDrawNode.mDelegate) {
        mTopRightDrawNode.mDelegate.mObject = this;
        (f32&)mTopRightDrawNode.mDelegate.mFunction = x13;
        (f32&)mTopRightDrawNode.mDelegate.mFunctionAdjustment = x14;
        field<s32>(this, 0x188) = (s32)data_003DA9A0;
    }
    mTopRightDrawNode.unlock();
    if (name) mTopRightDrawNode.mName.mStringTop = name;
}
