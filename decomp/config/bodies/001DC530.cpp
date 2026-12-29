void al::CommandListPatcher::flush()
{
    mPatchNum = 0;
    if (mIsPatchingNext != mIsPatching) mIsPatching = mIsPatchingNext;
    if (mFlushStart != mFlushEnd) flushDataCache(mFlushStart, (s32)(mFlushEnd - mFlushStart));
    mFlushStart = NULL;
    mFlushEnd = NULL;
}
