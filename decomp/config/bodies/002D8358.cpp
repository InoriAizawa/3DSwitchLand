void PoleNrvClimb::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    Pole* host = (Pole*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) rp::startPuppetAction(host->mPuppet, sead::SafeString("SquarePoleClimb"));
    bool isDash = rp::isPadHoldDash(0);
    rp::setPuppetAnimRate(host->mPuppet, !isDash ? 1.0f : 1.5f);
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, host);
    bool isDashNow = rp::isPadHoldDash(0);
    f32 upY = up.y;
    f32 climbSpeed = isDashNow ? 10.5f : 7.0f;
    f32 puppetHeight = host->mPuppetHeight;
    if (!(upY > 0.0f)) climbSpeed = -climbSpeed;
    host->mPuppetHeight = puppetHeight + climbSpeed;
    bool isHoldDown = rp::isPadHoldDown(0);
    if (!isHoldDown) {
        bool isHoldUp = rp::isPadHoldUp(0);
        if (!isHoldUp) {
            rp::setPuppetAnimRate(host->mPuppet, 1.0f);
            al::setNerve(host, &sPoleNrvBindWait);
            return;
        }
        bool isTriggerJump = rp::isPadTriggerJump(0);
        if (isTriggerJump) {
            rp::setPuppetAnimRate(host->mPuppet, 1.0f);
            al::setNerve(host, &sPoleNrvJump);
        }
    } else {
        al::setNerve(host, &sPoleNrvFall);
    }
}