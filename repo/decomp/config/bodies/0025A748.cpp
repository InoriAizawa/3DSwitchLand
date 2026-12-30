void Koopa::setLookAtPlayer(bool isLookAt)
{
    sead::Vector3f lookAtPos;
    if (!isLookAt) {
        mParts->mEyeController->mIsValid = false;
        return;
    }
    lookAtPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    mParts->mEyeController->setTargetPos(lookAtPos);
}
