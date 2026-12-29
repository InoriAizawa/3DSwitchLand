void TreeA::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f up;
    sead::Vector3f startOffset;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    f32 z;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    vector.setMul(up, -200.0f);
    arrow = vector;
    sead::Vector3f* trans = &al::getTrans(this);
    vector2.setMul(up, 50.0f);
    startOffset = vector2;
    vector3.setAdd(*trans, startOffset);
    arrowStart = vector3;
    al::attachMtxConnectorToCollision(mMtxConnector, this, arrowStart, arrow);
    sead::Vector3f* initTrans = &al::getTrans(this);
    f32 x19 = initTrans->x;
    f32 y = initTrans->y;
    mInitTrans.z = initTrans->z;
    mInitTrans.x = x19;
    mInitTrans.y = y;
    sead::Quatf* initQuat = &al::getQuat(this);
    f32 x24 = initQuat->x;
    f32 y2 = initQuat->y;
    z = initQuat->z;
    mInitQuat.w = initQuat->w;
    mInitQuat.x = x24;
    mInitQuat.y = y2;
    mInitQuat.z = z;
}