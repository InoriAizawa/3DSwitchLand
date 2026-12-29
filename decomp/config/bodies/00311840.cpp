void KinopioNrvTurn::execute(al::NerveKeeper* keeper)
{
    Kinopio* host = (Kinopio*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host, "Turn");
        host->mFaceStep = 0;
    }
    sead::Vector3f lookAtPos = sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    if (host->mItemKind != 0 && !host->mIsItemThrown) {
        const sead::Vector3f& playerPos = rp::getPlayerPos();
        sead::Vector3f frontDir;
        al::calcFrontDir(&frontDir, host);
        if (al::isNear(host, playerPos, 200.0f) && al::isFaceToTargetDegree(host, playerPos, frontDir, 16.0f)) {
            al::setNerve(host, &sKinopioNrvTakeOut);
            return;
        }
    }
    if (al::isNear(host, rp::getPlayerPos(), 250.0f)) {
        al::startMtpAnim(host, "Smile");
        if (!host->mIsSmile && (host->mItemKind == 0 || host->mIsItemThrown)) {
            al::startSeByName((al::IUseAudioKeeper*)((u8*)host + 0x8), "SeSvKinopioSmile");
            host->mIsSmile = true;
        }
    } else {
        al::startMtpAnim(host, "Blink");
        host->mIsSmile = false;
    }

    const sead::Vector3f& playerPos = rp::getPlayerPos();
    sead::Vector3f frontDir;
    al::calcFrontDir(&frontDir, host);
    if (al::isNear(host, playerPos, 500.0f) && !al::isFaceToTargetDegreeHV(host, playerPos, frontDir, 1.0f, 180.0f)) {
        sead::Vector3f toPlayer;
        toPlayer.setSub(rp::getPlayerPos(), al::getTrans(host));
        sead::Vector3f turnDir = toPlayer;
        al::normalizeOrDirZ(&turnDir);
        al::turnQuatToDirection(host, turnDir, 5.0f);
        host->mFaceStep = 0;
        return;
    }
    if (++host->mFaceStep == 10) al::setNerve(host, &sKinopioNrvWait);
}
