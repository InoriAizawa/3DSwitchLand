void RailCamera::calc()
{
    sead::Vector3f temp8;
    sead::Vector3f temp7;
    sead::Vector3f temp6;
    sead::Vector3f temp5;
    sead::Vector3f temp4;
    sead::Vector3f addend3;
    sead::Vector3f vector6;
    sead::Vector3f temp3;
    sead::Vector3f addend2;
    sead::Vector3f vector5;
    sead::Vector3f lookAt;
    sead::Vector3f cameraPos;
    sead::Vector3f temp2;
    sead::Vector3f vector4;
    sead::Vector3f addend;
    sead::Vector3f vector3;
    sead::Vector3f sideOffset;
    sead::Vector3f sideDir;
    sead::Vector3f temp;
    f32 y;
    f32 rate;
    f32 z;
    if (mSpeed > 0.0f && mIsShakeBeforeStart && mShakeStep < 0x3C) {
        rp::startCameraShakeMiddle();
        mShakeStep++;
    }
    lookAt = *&sead::Vector3f::zero;
    if (!(mSpeed > 0.0f)) {
        calcNearestRailPos(&lookAt);
    } else {
        al::RailRider* railRider = mRailKeeper->mRailRider;
        f32 x7 = railRider->mPosition.x;
        y = railRider->mPosition.y;
        lookAt.z = railRider->mPosition.z;
        lookAt.x = x7;
        lookAt.y = y;
    }
    f32 x11 = cosF(mSideDegree * 0.017453292f);
    f32 x12 = sinF(mSideDegree * 0.017453292f);
    sideDir.x = x11;
    sideDir.y = 0.0f;
    sideDir.z = x12;
    sideOffset.setMul(sideDir, mSideOffset);
    vector3 = sideOffset;
    temp.setMul(sead::Vector3f::ey, mUpOffset);
    vector4 = temp;
    temp2.setAdd(vector3, vector4);
    addend = temp2;
    lookAt.setAdd(lookAt, addend);
    cameraPos = *&sead::Vector3f::zero;
    al::calcCameraPos(&cameraPos, lookAt, mDistance, mAngleV, mAngleH);
    if (!al::isCameraStarted()) {
        rate = 0.2f;
    } else {
        rate = 1.0f;
    }
    f32 keepRate = 1.0f - rate;
    temp3.setMul(cameraPos, rate);
    vector5 = temp3;
    temp4.setMul(mPosition, keepRate);
    addend2 = temp4;
    temp5.setAdd(vector5, addend2);
    f32 y2 = temp5.y;
    z = temp5.z;
    mPosition.x = temp5.x;
    mPosition.y = y2;
    mPosition.z = z;
    temp6.setMul(lookAt, rate);
    vector6 = temp6;
    temp7.setMul(mLookAt, keepRate);
    addend3 = temp7;
    temp8.setAdd(vector6, addend3);
    f32 y3 = temp8.y;
    f32 z2 = temp8.z;
    mLookAt.x = temp8.x;
    mLookAt.y = y3;
    mLookAt.z = z2;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}
