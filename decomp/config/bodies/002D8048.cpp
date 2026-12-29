void Pole::control()
{
    sead::Vector3f clippingOffset;
    sead::Vector3f up;
    sead::Vector3f top;
    sead::Vector3f newUp;
    sead::Vector3f upOffset;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    top.z = trans->z;
    top.x = transX;
    top.y = transY;
    top.setMulAdd(mUpJointTrans.y + 100.0f, up, top);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    al::calcClosestSegmentPoint(&mBindSensorPos, rp::getPlayerPos(), *vector3f2, top);
    al::setTrans(this, mInitialTrans);
    al::setQuat(this, mInitialQuat);
    al::connectPoseQT(this, mMtxConnector);
    newUp = sead::Vector3f::ey;
    al::calcUpDirByQuat(&newUp, this);
    sead::Vector3f* newTrans = &al::getTrans(this);
    upOffset.setMul(newUp, al::getClippingRadius(this) * 0.5f);
    clippingOffset = upOffset;
    mClippingPos.setAdd(*newTrans, clippingOffset);
}