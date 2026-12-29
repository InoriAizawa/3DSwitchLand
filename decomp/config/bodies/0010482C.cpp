sead::GraphicsCtr::GraphicsCtr()
{
    mOwnerThread = 0;
    mLockCount = 0;
    mViewport.mX = 0;
    mViewport.mHeight = 0x140;
    mViewport.mY = 0;
    mViewport.mWidth = 0xF0;
    mScissor.mIsEnabled = true;
    mScissor.mX = 0;
    mScissor.mHeight = 0x140;
    mScissor.mScreenWidth = 0x100;
    mScissor.mScreenHeight = 0x140;
    mScissor.mY = 0;
    mScissor.mWidth = 0xF0;
}
