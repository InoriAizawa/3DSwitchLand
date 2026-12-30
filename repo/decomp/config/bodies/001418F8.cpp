bool KoopaDoorLast::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    sead::Vector3f toDoor;
    bool v;
    if (!rp::isMsgBindStart(msg)) {
        if (rp::isMsgBindInit(msg)) {
            mPuppet = rp::startPlayerPuppet(self, other);
            rp::stopTimeLimit();
            rp::invalidateStageOperation();
            al::invalidateClipping(this);
            if (!rp::isPuppetActionPlaying(mPuppet, sead::SafeString("Move"))) {
                rp::startPuppetAction(mPuppet, sead::SafeString("RunCourseSelect"));
                rp::setPuppetAnimRate(mPuppet, 2.0f);
            }
            al::setNerve(this, &sKoopaDoorLastNrvEnter);
            return true;
        }
        v = rp::isMsgBindCancel(msg);
        if (v) {
            mPuppet = NULL;
            al::setNerve(this, &sKoopaDoorLastNrvEnd);
            return true;
        }
    } else {
        if (al::isNerve(this, &sKoopaDoorLastNrvOpen) && rp::isPlayerOnGround()) {
            al::calcFrontDir(&frontDir, this);
            toDoor.setSub(al::getTrans(this), other->mPosition);
            if (frontDir.x * toDoor.x + frontDir.y * toDoor.y + frontDir.z * toDoor.z > 300.0f) {
                v = true;
                return v;
            }
        }
        v = false;
    }
    return v;
}
