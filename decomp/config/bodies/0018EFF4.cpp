void PlayerActionWallHit::setup()
{
    ((PlayerActionBrakeAnim*)this)->PlayerActionBrakeAnim::setup();
    mCollisionSizeChanger->startSquat();
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    if (mParts->mCollision->isTouchFrontWall()) {
        PlayerCollisionHit wallHit;
        wallHit.mNormal.x = 0.0f;
        wallHit.mNormal.y = 0.0f;
        wallHit.mNormal.z = 0.0f;
        wallHit.mFloorCode = 0;
        wallHit.mWallCode = 0;
        wallHit.mSoundCode = 0;
        wallHit.mCollisionParts = NULL;
        mParts->mCollision->getFrontWallHit(&wallHit);
        sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
        PlayerConst* playerConst = rp::getPlayerConst();
        sead::Vector3f hitVelocity;
        hitVelocity.setMul(wallHit.mNormal, playerConst->getWallHitSpeed());
        velocity->setAdd(*velocity, hitVelocity);
    }
}
