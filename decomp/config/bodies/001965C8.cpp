void PlayerActionJumpBroad::move()
{
    PlayerConst* playerConst = rp::getPlayerConst();

    sead::Vector3f horizontalVelocity;
    al::verticalizeVec(&horizontalVelocity, mParts->mProperty->mOppositeGravity, mParts->mProperty->mVelocity);
    f32 sideAccel = playerConst->getJumpBroadSideAccel();
    f32 frontSpeedMin = playerConst->getJumpBroadFrontSpeedMin();
    f32 brakeAccel = playerConst->getJumpBroadBrakeAccel();
    rp::updatePlayerVelocityByInput(&horizontalVelocity, mParts->mProperty, mParts->mInput, brakeAccel, frontSpeedMin, sideAccel);

    sead::Vector3f verticalVelocity;
    f32 upSpeed = al::parallelizeVec(&verticalVelocity, mParts->mProperty->mOppositeGravity, mParts->mProperty->mVelocity);
    const sead::Vector3f& up = mParts->mProperty->mOppositeGravity;
    sead::Vector3f fall;
    fall.setMul(up, mParam->getGravityAccel(upSpeed));
    verticalVelocity.setSub(verticalVelocity, fall);
    const sead::Vector3f& newUp = mParts->mProperty->mOppositeGravity;
    f32 newUpSpeed = verticalVelocity.x * newUp.x + verticalVelocity.y * newUp.y + verticalVelocity.z * newUp.z;
    if (newUpSpeed < -playerConst->getFallSpeedMax()) {
        f32 fallSpeedMax = playerConst->getFallSpeedMax();
        f32 speed = __builtin_sqrtf(verticalVelocity.x * verticalVelocity.x + verticalVelocity.y * verticalVelocity.y + verticalVelocity.z * verticalVelocity.z);
        if (speed > 0.0f) {
            f32 rate = fallSpeedMax / speed;
            verticalVelocity.x *= rate;
            verticalVelocity.y *= rate;
            verticalVelocity.z *= rate;
        }
    }
    mParts->mProperty->mVelocity.setAdd(verticalVelocity, horizontalVelocity);

    // On the ground without any input nothing of the speed along it stays.
    if (mParts->mProperty->mVelocity.y < 0.0f && mParts->mCollision->isOnGround() && al::isNearZero(mParts->mInput->getMoveInput(), 0.001f) &&
        !mParts->mInput->isHoldSquat()) {
        al::parallelizeVec(&mParts->mProperty->mVelocity, mParts->mProperty->mUpVec, mParts->mProperty->mVelocity);
    }
}
