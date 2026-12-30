void Pole::init(const al::ActorInitInfo& info)
{
    sead::Vector3f up2;
    sead::Vector3f lengthOffset;
    sead::Vector3f pushOffsetSum;
    sead::Vector3f clippingOffset;
    sead::Vector3f reactionOffset;
    sead::Vector3f upDir;
    s32 poleType;
    sead::Vector3f up;
    sead::Vector3f upOffset;
    al::initActor(this, info);
    sead::Vector3f* scale = &al::getScale(this);
    mUpJointTrans.y = (scale->y - 1.0f) * 100.0f;
    al::initJointLocalTransController(this, &mUpJointTrans, "Up");
    al::setScaleAll(this, 1.0f);
    f32 halfLength = (mUpJointTrans.y + 100.0f) * 0.5f;
    al::setClippingInfo(this, &mClippingPos, halfLength + 100.0f);
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* trans = &al::getTrans(this);
    upOffset.setMul(up, al::getClippingRadius(this) * 0.5f);
    clippingOffset = upOffset;
    mClippingPos.setAdd(*trans, clippingOffset);
    sead::Vector3f* currentTrans = &al::getTrans(this);
    f32 transX = currentTrans->x;
    f32 transY = currentTrans->y;
    mBindSensorPos.z = currentTrans->z;
    mBindSensorPos.x = transX;
    mBindSensorPos.y = transY;
    al::setHitSensorPosPtr(this, "Bind", &mBindSensorPos);
    al::setSensorRadius(this, "Reaction", halfLength + 50.0f);
    al::setHitSensorPosPtr(this, "Reaction", &mClippingPos);
    reactionOffset.x = 0.0f;
    reactionOffset.y = 200.0f;
    reactionOffset.z = 0.0f;
    al::setSensorFollowPosOffset(this, "Reaction", reactionOffset);
    upDir = sead::Vector3f::ey;
    al::calcUpDirByQuat(&upDir, this);
    if (al::isReverseDirection(upDir, sead::Vector3f::ey, 0.01f)) {
        f32 upJointY = mUpJointTrans.y;
        lengthOffset.x = 0.0f;
        lengthOffset.y = upJointY + 100.0f;
        lengthOffset.z = 0.0f;
        pushOffsetSum.setAdd(lengthOffset, al::getSensorFollowPosOffset(this, "Push"));
        up2 = pushOffsetSum;
        al::setSensorFollowPosOffset(this, "Push", up2);
    }
    mCamera = al::initObjectCamera(this, info, "");
    mMtxConnector = new al::MtxConnector();
    poleType = -1;
    al::tryGetArg0(&poleType, info);
    if (poleType == 0) mFaceNum = 2;
    al::initNerve(this, &sPoleNrvWait, 0);
    makeActorAppeared();
}