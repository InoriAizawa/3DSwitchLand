// Turns the speed along the ground into the jump's own and adds the way up.
void PlayerActionJumpBroad::setup()
{
    sead::Vector3f frontVelocity;
    al::parallelizeVec(&frontVelocity, mParts->mProperty->mFrontVec, mParts->mProperty->mVelocity);
    al::verticalizeVec(&frontVelocity, mParts->mProperty->mOppositeGravity, frontVelocity);
    if (al::isNearZero(frontVelocity, 0.001f)) frontVelocity = mParts->mProperty->mFrontVec;

    f32 frontSpeed = mParam->getFrontSpeed();
    f32 length = __builtin_sqrtf(frontVelocity.x * frontVelocity.x + frontVelocity.y * frontVelocity.y + frontVelocity.z * frontVelocity.z);
    if (length > 0.0f) {
        f32 scale = frontSpeed / length;
        frontVelocity.x *= scale;
        frontVelocity.y *= scale;
        frontVelocity.z *= scale;
    }

    sead::Vector3f upVelocity;
    f32 upSpeed = al::parallelizeVec(&upVelocity, mParts->mProperty->mOppositeGravity, mParts->mProperty->mVelocity);
    PlayerProperty* property = mParts->mProperty;
    sead::Vector3f result;
    result.setMul(property->mOppositeGravity, mParam->getUpSpeed(upSpeed));
    sead::Vector3f jumpVelocity = result;
    result.setAdd(upVelocity, jumpVelocity);
    sead::Vector3f sum = result;
    result.setAdd(sum, frontVelocity);
    property->mVelocity = result;

    mParts->mAnimator->startAnim(sead::SafeString("JumpBroad"));
    mParts->mCollision->takeOverGroundVelocity();
    mParts->mAttack->validate();
}
