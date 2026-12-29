void Pole::initAfterPlacement()
{
    sead::Vector3f startSum;
    sead::Vector3f upOffset;
    sead::Vector3f up;
    sead::Vector3f startOffset;
    sead::Vector3f start;
    sead::Vector3f arrow;
    sead::Vector3f downArrow;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    downArrow.setMul(up, -200.0f);
    arrow = downArrow;
    sead::Vector3f* trans = &al::getTrans(this);
    upOffset.setMul(up, 50.0f);
    startOffset = upOffset;
    startSum.setAdd(*trans, startOffset);
    start = startSum;
    al::attachMtxConnectorToCollision(mMtxConnector, this, start, arrow);
    sead::Vector3f* currentTrans = &al::getTrans(this);
    f32 transX = currentTrans->x;
    f32 transY = currentTrans->y;
    mInitialTrans.z = currentTrans->z;
    mInitialTrans.x = transX;
    mInitialTrans.y = transY;
    sead::Quatf* quatf = &al::getQuat(this);
    f32 quatX = quatf->x;
    f32 quatY = quatf->y;
    f32 quatZ = quatf->z;
    mInitialQuat.w = quatf->w;
    mInitialQuat.x = quatX;
    mInitialQuat.y = quatY;
    mInitialQuat.z = quatZ;
}