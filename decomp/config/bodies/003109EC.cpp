bool Kabehei::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f attackerOffset;
    if (!al::isNerve(this, &sKabeheiNrvBreak)) {
        if (!al::isMsgPlayerInvincibleTouch(msg)) {
            if (!al::isMsg8(msg)) {
                if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerStatueTouch(msg)) return false;
                attackerOffset = *&sead::Vector3f::zero;
                al::calcTransLocalOffset(&attackerOffset, this, other->mPosition);
                f32 offsetX = attackerOffset.x;
                if (!(offsetX > 0.0f)) offsetX = -offsetX;
                if (offsetX >= 100.0f) return false;
                f32 offsetY = attackerOffset.y;
                if (!(0.0f < offsetY) || offsetY >= 100.0f) return false;
                f32 offsetZ = attackerOffset.z;
                if (!(0.0f < offsetZ)) offsetZ = -offsetZ;
                if (offsetZ >= 75.0f) return false;
            }
        } else {
            rp::addPlayerInvincibleCombo(other, self);
        }
        rp::startHitReactionBlowHitByMsg(msg, this);
        al::LiveActor* breakModel = al::getSubActor(this, "\211\363\202\352\203\202\203\146\203\213" /* 壊れモデル */);
        breakModel->appear();
        al::invalidateCollisionParts(this);
        al::setNerve(this, &sKabeheiNrvBreak);
        return true;
    }
    return false;
}
