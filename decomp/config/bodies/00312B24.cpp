void NutLift::control()
{
    mPrevTouchPos = mTouchPos;
    mIsPlayerOnPrev = mIsPlayerOn;
    mIsPlayerOn = false;

    // It turns back by itself.
    f32 prevRotateDegree = mRotateDegree;
    f32 rotateSpeed = mRotateSpeed - 0.1f;
    mRotateDegree = prevRotateDegree + rotateSpeed;
    mRotateSpeed = rotateSpeed * 0.95f;
    if (mRotateDegree < 0.0f) {
        mRotateDegree = 0.0f;
        if (mRotateSpeed > -0.5f) {
            mRotateSpeed = 0.0f;
        } else {
            mRotateSpeed *= -0.5f;
            al::startHitReaction(this, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
        }
    }
    if (mRotateDegree > mMaxRotateDegree) {
        mRotateDegree = mMaxRotateDegree;
        if (prevRotateDegree < mMaxRotateDegree) al::startHitReaction(this, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
    }

    al::setQuatRotatedYDirDegree(this, mInitQuat, al::modf(360.0f - mRotateDegree, 360.0f));
    al::setTrans(this, mInitTrans);
    al::moveTransLocalAxis(this, 1, mRotateDegree * mMoveDistance / mMaxRotateDegree);
}
