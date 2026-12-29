void Pole::calcAnim()
{
    sead::Vector3f front2;
    sead::Vector3f puppetTransSum;
    sead::Vector3f puppetOffset;
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Vector3f puppetTrans;
    sead::Vector3f heightOffset;
    sead::Vector3f rotateAxis;
    f32 puppetHeight;
    f32 otherHeightLimit;
    al::LiveActor::calcAnim();
    if (mPuppet) {
        up = sead::Vector3f::ey;
        al::calcUpDirByQuat(&up, this);
        bool isReverse = al::isReverseDirection(up, rp::getPuppetUp(mPuppet), 0.01f);
        f32 heightLimit = 100.0f;
        f32 upJointY = mUpJointTrans.y;
        s32 isUpsideDown = isReverse;
        if (isUpsideDown == 0) {
            puppetHeight = mPuppetHeight;
            heightLimit = upJointY + heightLimit - 90.0f;
            otherHeightLimit = 120.0f;
            if (!(puppetHeight < otherHeightLimit)) {
                if (puppetHeight > heightLimit) goto L1F;
                goto L31;
            }
        } else {
            puppetHeight = mPuppetHeight;
            otherHeightLimit = upJointY + heightLimit - 70.0f;
            if (heightLimit > puppetHeight) goto L1F;
            if (!(puppetHeight > otherHeightLimit)) goto L31;
        }
        puppetHeight = otherHeightLimit;
        goto L31;
    L1F:;
        puppetHeight = heightLimit;
    L31:;
        mPuppetHeight = puppetHeight;
        sead::Vector3f* trans = &al::getTrans(this);
        heightOffset.setMul(up, mPuppetHeight);
        puppetOffset = heightOffset;
        puppetTransSum.setAdd(*trans, puppetOffset);
        puppetTrans = puppetTransSum;
        rp::setPuppetTrans(mPuppet, puppetTrans);
        front = sead::Vector3f::ez;
        al::calcFrontDirByQuat(&front, this);
        front2.x = -front.x;
        front2.y = -front.y;
        front2.z = -front.z;
        if (isUpsideDown == 0) {
            rotateAxis = up;
        } else {
            f32 axisX = -up.x;
            f32 axisY = -up.y;
            rotateAxis.z = -up.z;
            rotateAxis.x = axisX;
            rotateAxis.y = axisY;
        }
        al::rotateVectorDegree(&front2, rotateAxis, 360.0f / (f32)mFaceNum * (f32)mFaceIndex);
        rp::setPuppetFront(mPuppet, front2);
    }
}