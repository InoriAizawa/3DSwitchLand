bool KoopaDoor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    sead::Vector3f toDoor;
    bool isReceived;
    if (rp::isMsgBindStart(msg)) {
        if (al::isNerve(this, &sKoopaDoorNrvOpen) && rp::isPlayerOnGround()) {
            al::calcFrontDir(&frontDir, this);
            toDoor.setSub(al::getTrans(this), other->mPosition);
            if (frontDir.x * toDoor.x + frontDir.y * toDoor.y + frontDir.z * toDoor.z > 0.0f) return true;
        }
        isReceived = false;
        return isReceived;
    }
    if (!rp::isMsgBindInit(msg)) {
        isReceived = rp::isMsgBindCancel(msg);
        if (!isReceived) return isReceived;
        mPuppet = NULL;
        al::setNerve(this, &sKoopaDoorNrvOpen);
        rp::validateSceneInput();
        al::validateClipping(this);
    } else {
        mPuppet = rp::startPlayerPuppet(self, other);
        rp::stopTimeLimit();
        rp::invalidateStageOperation();
        al::invalidateClipping(this);
        if (!rp::isPuppetActionPlaying(mPuppet, sead::SafeString("Move"))) {
            mRunSpeed = 14.5f;
            rp::startPuppetAction(mPuppet, sead::SafeString("RunCourseSelect"));
            rp::setPuppetAnimRate(mPuppet, 2.0f);
        } else {
            sead::Vector3f* puppetVelocity = &rp::getPuppetVelocity(mPuppet);
            f32 velocityX = puppetVelocity->x;
            f32 velocityY = puppetVelocity->y;
            f32 velocityZ = puppetVelocity->z;
            mRunSpeed = __builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ);
        }
        al::setNerve(this, &sKoopaDoorNrvEnter);
    }
    return true;
}
