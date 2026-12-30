bool Telescope::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    sead::Vector3f standPosWork;
    sead::Vector3f frontOffset;
    sead::Vector3f standPos;
    sead::Vector3f frontOffsetWork;
    bool isReceived;
    if (!rp::isMsgBindStart(msg)) {
        if (!rp::isMsgBindInit(msg)) {
            if (rp::isMsgBindCancel(msg)) {
                endLook();
                return true;
            }
            if (!al::isSensorBindable(self) && !al::isNerve(this, &sTelescopeNrvBindStart) && !al::isNerve(this, &sTelescopeNrvLookStart) && !al::isNerve(this, &sTelescopeNrvLook) && !al::isNerve(this, &sTelescopeNrvLookEnd)) {
                if (al::isMsgPlayerFloorTouch(msg)) {
                    al::setNerve(this, &sTelescopeNrvStepOnto);
                    return true;
                }
                if (!al::isNerve(this, &sTelescopeNrvStepOnto)) {
                    if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg) && !al::isMsgKickKouraReflect(msg)) {
                        isReceived = al::isMsgPlayerTailAttack(msg);
                        if (!isReceived) return isReceived;
                        if (!al::isNerve(this, &sTelescopeNrvReactionTail)) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                            al::setNerve(this, &sTelescopeNrvReactionTail);
                            return true;
                        }
                    } else {
                        al::setNerve(this, &sTelescopeNrvReaction);
                        if (!al::isMsgPlayerFireBallAttack(msg)) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                            return true;
                        }
                        if (rp::reflectFireBall(other, self)) {
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                        }
                    }
                }
            }
            return false;
        }
        mPuppet = rp::startPlayerPuppet(self, other);
        rp::startPuppetAction(mPuppet, sead::SafeString("Wait"));
        frontDir = *&sead::Vector3f::ez;
        al::calcFrontDir(&frontDir, this);
        sead::Vector3f* actorTrans = &al::getTrans(this);
        frontOffsetWork.setMul(frontDir, 90.0f);
        frontOffset = frontOffsetWork;
        standPosWork.setSub(*actorTrans, frontOffset);
        standPos = standPosWork;
        rp::setPuppetTrans(mPuppet, standPos);
        rp::setPuppetVelocity(mPuppet, sead::Vector3f::zero);
        rp::hideCounterCoin();
        rp::invalidateStageOperation();
        mPrevSoundListenerPoser = al::setSoundListenerPoser("\203\112\203\201\203\211\210\312\222\165\203\111\203\164\203\132\203\142\203\147Fovy" /* カメラ位置オフセットFovy */);
        al::setNerve(this, &sTelescopeNrvBindStart);
        isReceived = true;
        return isReceived;
    }
    return true;
}
