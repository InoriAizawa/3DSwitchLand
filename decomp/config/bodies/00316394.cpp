void Nokonoko::control()
{
    sead::Vector3f lookAtPos;
    if (al::isNerve(this, &sNokonokoNrvBlowDown) || al::isNerve(this, &sNokonokoNrvTrample) || al::isNerve(this, &sNokonokoNrvTailAttack) || al::isNerve(this, &sNokonokoNrvKill)) {
        mLookAtController->mIsValid = false;
        return;
    }
    lookAtPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    mLookAtController->setTargetPos(lookAtPos);
}
