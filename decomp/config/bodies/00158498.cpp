void BunbunStateBattleVs2::control()
{
    sead::Vector3f vector2;
    if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvWait) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvRecoverSign) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvRecover) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvSpinAttack) || !mStateSpinAttack->isAttackSign())) {
        mJointLookAtController->mIsValid = false;
        return;
    }
    vector2 = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&vector2);
    mJointLookAtController->setTargetPos(vector2);
}
