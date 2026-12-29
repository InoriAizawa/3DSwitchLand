void KickKoura::startReaction(u32 msg, al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool isStatueTouch = al::isMsgPlayerStatueTouch(msg);
    s32 reactionNum = mReactionNum;
    if (!isStatueTouch) {
        reactionNum++;
        mReactionNum = reactionNum;
    }
    if (reactionNum > 1) {
        s32 seIndex = mAttackNum - 2;
        if (seIndex < 0) {
            seIndex = 0;
        } else if (seIndex > 6) {
            seIndex = 6;
        }
        al::setSeParam(al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatEnemySequentially"), 0, (s16)seIndex);
    }
    if ((u32)mReactionNum >= 5) {
        sead::Quatf* quatf = &al::getQuat(this);
        rp::appearOneUpPopUp(this, al::getTrans(this), *quatf);
        al::startHitReactionBreak(this);
        kill();
        return;
    }
    vector6 = *&sead::Vector3f::ez;
    al::calcDirBetweenSensorsH(&vector6, other, self);
    vector.setMul(vector6, 4.0f);
    vector2 = vector;
    al::setVelocity(this, vector2);
    vector4.setMul(sead::Vector3f::ey, 40.0f);
    vector5 = vector4;
    al::addVelocity(this, vector5);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    mRotateSpeed = 20.0f;
    al::invalidateClipping(this);
    al::setNerve(this, &sKickKouraNrvBlow);
}
