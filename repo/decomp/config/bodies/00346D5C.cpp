void PeachNrvCaptivityWaitR::execute(al::NerveKeeper* a1)
{
    sead::Vector3f toPlayerDir;
    sead::Vector3f lookAtPos;
    sead::Vector3f frontDir;
    sead::Vector3f toPlayer;
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "CaptivityWaitR");
    lookAtPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    host->mJointLookAtController->setTargetPos(lookAtPos);
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    toPlayer.setSub(*playerPos, al::getTrans(host));
    toPlayerDir = toPlayer;
    al::normalizeOrZero(&toPlayerDir);
    al::calcFrontDir(&frontDir, host);
    f32 frontDot = frontDir.x * toPlayerDir.x + frontDir.y * toPlayerDir.y + frontDir.z * toPlayerDir.z;
    if (frontDot < -0.6f) {
        al::setNerve(host, &sPeachNrvCaptivityWaitL);
        return;
    }
    if (frontDot <= -0.6f || frontDot >= 0.6f) return;
    al::setNerve(host, &sPeachNrvCaptivityWait);
}
