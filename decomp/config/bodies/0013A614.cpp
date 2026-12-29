void GyroLauncher::endByWallHit()
{
    sead::Vector3f velocity = rp::getPuppetVelocity(mPlayerPuppet);

    const sead::Vector3f& gravity = al::getGravity(this);
    sead::Vector3f up = { -gravity.x, -gravity.y, -gravity.z };
    sead::Quatf quat;
    al::makeQuatUpFront(&quat, up, mLaunchDir);
    rp::setPuppetQuat(mPlayerPuppet, quat);
    rp::startPuppetAction(mPlayerPuppet, "RollingHit");

    sead::Vector3f hitNormal;
    if (rp::isPuppetTouchCeiling(mPlayerPuppet)) {
        rp::getPuppetCeilingNormal(&hitNormal, mPlayerPuppet);
    } else if (rp::isPuppetTouchWall(mPlayerPuppet)) {
        rp::getPuppetWallNormal(&hitNormal, mPlayerPuppet);
    }
    al::reboundVecRestrict(&velocity, hitNormal, 1.0f, 0.0f);

    f32 speed = __builtin_sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
    if (speed > 0.0f) {
        f32 rate = 1.0f / speed;
        velocity.x *= rate;
        velocity.y *= rate;
        velocity.z *= rate;
    }
    velocity.y = 20.0f;
    rp::setPuppetVelocity(mPlayerPuppet, velocity);
    rp::startPuppetUpperPunchTimer(mPlayerPuppet, 15);
    rp::endPuppetAndNull(&mPlayerPuppet, NULL);

    al::endCamera(mAimCamera);
    if (mOverheadCamera) al::endCamera(mOverheadCamera);
    if (mFlags.mIsHideModel) al::showModel(this);
    al::validateClipping(this);
    al::validateCollisionParts(this);
    al::startHitReaction(this, "\225\307\203\161\203\142\203\147" /* 壁ヒット */);
    al::setNerve(this, &sGyroLauncherNrvWait);
}
