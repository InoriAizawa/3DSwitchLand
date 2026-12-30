void KinopioPropeller::updateMtx()
{
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    sead::Vector3f pos;
    sead::Matrix34f rootMtx;
    sead::Vector3f propellerOffset;
    nn::math::MTX34Copy(&rootMtx, al::getJointMtxPtr(mHost, "JointRoot"));
    upDir = *&sead::Vector3f::ey;
    upDir.x = rootMtx.m[0][0];
    upDir.y = rootMtx.m[1][0];
    upDir.z = rootMtx.m[2][0];
    sideDir = *&sead::Vector3f::ez;
    sideDir.x = rootMtx.m[0][1];
    sideDir.y = rootMtx.m[1][1];
    sideDir.z = rootMtx.m[2][1];
    pos = *&sead::Vector3f::zero;
    pos.x = rootMtx.m[0][3];
    pos.y = rootMtx.m[1][3];
    pos.z = rootMtx.m[2][3];
    makeIdentity(&mBlockMtx);
    al::makeMtxUpSidePos(&mBlockMtx, upDir, sideDir, pos);
    ::copyMatrix(&mPropellerMtx, &mBlockMtx);
    if (al::normalizeOrZero(&upDir)) upDir = *&sead::Vector3f::ey;
    propellerOffset.setMul(upDir, 90.0f);
    f32 x24 = mPropellerMtx.m[1][3] + propellerOffset.y;
    f32 x25 = mPropellerMtx.m[2][3] + propellerOffset.z;
    mPropellerMtx.m[0][3] += propellerOffset.x;
    mPropellerMtx.m[1][3] = x24;
    mPropellerMtx.m[2][3] = x25;
}
