void Pole::exeFall()
{
    sead::Vector3f up;
    f32 animRate;
    if (al::isFirstStep(this)) {
        rp::startPuppetAction(mPuppet, sead::SafeString("SquarePoleFall"));
        mFallSpeed = 17.0f;
    }
    if (rp::isPadHoldDash(0)) {
        animRate = 1.5f;
    } else {
        animRate = 1.0f;
    }
    rp::setPuppetAnimRate(mPuppet, animRate);
    mFallSpeed *= 0.99f;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    bool isDash = rp::isPadHoldDash(0);
    f32 fallSpeed = mFallSpeed;
    f32 upY = up.y;
    if (isDash) fallSpeed *= 1.5f;
    f32 puppetHeight = mPuppetHeight;
    if (upY > 0.0f) fallSpeed = -fallSpeed;
    mPuppetHeight = puppetHeight + fallSpeed;
    if (!rp::isPadHoldUp(0)) {
        if (!rp::isPadHoldDown(0)) {
            rp::setPuppetAnimRate(mPuppet, 1.0f);
            al::setNerve(this, &sPoleNrvBindWait);
            return;
        }
        if (rp::isPadTriggerJump(0)) {
            rp::setPuppetAnimRate(mPuppet, 1.0f);
            al::setNerve(this, &sPoleNrvJump);
        }
    } else {
        al::setNerve(this, &sPoleNrvClimb);
    }
}