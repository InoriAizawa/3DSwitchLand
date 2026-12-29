void EnemyStatePressDownNrvPressDown::execute(al::NerveKeeper* keeper)
{
    EnemyStatePressDown* state = (EnemyStatePressDown*)keeper->mHost;
    al::LiveActor* actor = state->mActor;
    if (al::isFirstStep((al::IUseNerve*)state)) al::tryStartAction(actor, state->mActionName);

    sead::Vector3f target = rp::getPlayerPos();
    target.y += state->mParam->mPlayerOffsetY;
    if (al::getTrans(actor).y > target.y) {
        // Stays below the player: only what goes along gravity counts.
        target.setSub(target, al::getTrans(actor));
        al::setVelocity(actor, target);
        sead::Vector3f* velocity = al::getVelocityPtr(actor);
        al::parallelizeVec(velocity, al::getGravity(actor), *velocity);
    } else if (state->mIsOnGround) {
        al::setVelocityZero(actor);
    } else {
        al::addVelocityToGravity(actor, state->mParam->mGravityAccel);
        al::scaleVelocity(actor, state->mParam->mVelocityScale);
    }

    if (rp::isPlayerOnGround() && !state->mIsOnGround) {
        state->mIsOnGround = true;
        al::startHitReactionOnGround(actor);
    }

    bool isEnd = al::isActionEnd(actor) && state->mOnGroundStep >= state->mParam->mGroundStep;
    if (isEnd || al::isStep((al::IUseNerve*)state, state->mParam->mDownStep)) {
        al::startHitReactionDeath(actor);
        state->kill();
        return;
    }
    if (state->mIsOnGround) state->mOnGroundStep++;
}
