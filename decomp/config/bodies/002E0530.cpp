sead::StereoCamera::StereoCamera()
{
    nn::math::MTX34Copy(&mLeftCamera.mMatrix, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mLeftCamera.mDirectMatrix, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mRightCamera.mMatrix, &sIdentityMatrix34);
    nn::math::MTX34Copy(&mRightCamera.mDirectMatrix, &sIdentityMatrix34);
}
