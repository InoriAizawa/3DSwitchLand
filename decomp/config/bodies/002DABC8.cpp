sead::CalculateTask::CalculateTask(const sead::TaskConstructArg& arg, const char* name)
    : sead::TaskBase(arg, name), mCalcNode(NULL)
{
    mCalcNode.mName.mStringTop = (const char*)data_003A86FC;
    mCalcNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mCalcNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    f32 x13 = data_003A86EC;
    f32 x14 = data_003A86F0;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = this;
        (f32&)mCalcNode.mDelegate.mFunction = x13;
        (f32&)mCalcNode.mDelegate.mFunctionAdjustment = x14;
        field<s32>(this, 0x98) = (s32)data_003DA970;
    }
    mCalcNode.unlock();
    if (name) mCalcNode.mName.mStringTop = name;
}
