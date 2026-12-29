void PatanBoard::calcCloseRotate()
{
    if (!mNextBoard) {
        al::calcSideDirByQuat(&mCloseAxis, mInitQuat);
        mCloseAngle = sPatanBoardIsClosePlus ? 180.0f : -180.0f;
        return;
    }

    sead::Vector3f nextPivotTrans;
    al::rotateVecByQuat(&nextPivotTrans, mNextBoard->mInitQuat, mNextBoard->mOpenPivot);
    nextPivotTrans.setAdd(nextPivotTrans, mNextBoard->mInitTrans);
    sead::Vector3f toNextPivot;
    toNextPivot.setSub(nextPivotTrans, mInitTrans);

    // The pivot as this board sees it: turned by the inverse of its rotation.
    const sead::Quatf& quat = mInitQuat;
    sead::Quatf turned;
    turned.x = quat.z * toNextPivot.y - quat.y * toNextPivot.z + quat.w * toNextPivot.x;
    turned.y = quat.x * toNextPivot.z - quat.z * toNextPivot.x + quat.w * toNextPivot.y;
    turned.z = quat.y * toNextPivot.x - quat.x * toNextPivot.y + quat.w * toNextPivot.z;
    turned.w = quat.x * toNextPivot.x + quat.y * toNextPivot.y + quat.z * toNextPivot.z;
    mClosePivot.x = turned.x * quat.w + turned.y * quat.z - turned.z * quat.y + turned.w * quat.x;
    mClosePivot.y = turned.y * quat.w - turned.x * quat.z + turned.z * quat.x + turned.w * quat.y;
    mClosePivot.z = turned.x * quat.y - turned.y * quat.x + turned.z * quat.w + turned.w * quat.z;

    sead::Vector3f up;
    al::calcUpDirByQuat(&up, mInitQuat);
    al::normalize(&toNextPivot);
    crossProduct(&mCloseAxis, &up, &toNextPivot);
    al::normalize(&mCloseAxis);

    sead::Vector3f nextPivotToTrans;
    nextPivotToTrans.setSub(mNextBoard->mInitTrans, nextPivotTrans);
    f32 upward = nextPivotToTrans.x * up.x + nextPivotToTrans.y * up.y + nextPivotToTrans.z * up.z;
    f32 backward = -(nextPivotToTrans.x * toNextPivot.x + nextPivotToTrans.y * toNextPivot.y) - nextPivotToTrans.z * toNextPivot.z;
    mCloseAngle = atan2F(upward, backward) * 57.295776f;
    if (sPatanBoardIsClosePlus) {
        if (mCloseAngle < 0.0f) mCloseAngle += 360.0f;
    } else {
        if (mCloseAngle > 0.0f) mCloseAngle -= 360.0f;
    }
}
