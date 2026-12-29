void BunbunStateBattle::control()
{
    sead::Vector3f playerPos;
    if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvWait) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvRecoverSign) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvRecover) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvSpinAttack) || !mStateSpinAttack->isAttackSign())) {
        mJointLookAtController->mIsValid = false;
        return;
    }
    playerPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&playerPos);
    mJointLookAtController->setTargetPos(playerPos);
}
