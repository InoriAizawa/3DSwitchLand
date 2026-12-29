void BombHei::control()
{
    if (al::isOnGround(this, 0)) {
        sead::Quatf quat;
        al::calcFloorMoveQuat(this, &quat);
        sead::Vector3f* front = al::getFrontPtr(this);
        f32 x = front->x;
        f32 y = front->y;
        f32 z = front->z;
        f32 turnedX = quat.y * z - quat.z * y + quat.w * x;
        f32 turnedW = -(quat.x * x) - quat.y * y - quat.z * z;
        f32 turnedZ = quat.x * y - quat.y * x + quat.w * z;
        f32 turnedY = quat.z * x - quat.x * z + quat.w * y;
        front->x = turnedX * quat.w - turnedY * quat.z + turnedZ * quat.y - turnedW * quat.x;
        front->y = turnedY * quat.w + turnedX * quat.z - turnedZ * quat.x - turnedW * quat.y;
        front->z = turnedY * quat.x - turnedX * quat.y + turnedZ * quat.w - turnedW * quat.z;
    }
    s32 wallHitTimer = mWallHitTimer;
    if (wallHitTimer > 0) mWallHitTimer = wallHitTimer - 1;
    if (mIsFuseLit) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvBombHeiFuse", 2);
        if (mExplosionTimer <= 0x5A) {
            al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeEmLvBombHeiBlinkFast", 2);
            if (mExplosionTimer == 0x5A) al::startMclAnim(this, "Blink");
        }
        s32 v10 = mExplosionTimer - 1;
        mExplosionTimer = v10;
        if (v10 <= 0) {
            mIsFuseLit = false;
            bool v11 = al::isNerve(this, &sBombHeiNrvExplosion);
            if (!v11 && !al::isNerve(this, &sBombHeiNrvFireBallHit)) {
                al::setNerve(this, &sBombHeiNrvExplosion);
                return;
            }
        }
    }
    bool v15 = al::isNerve(this, &sBombHeiNrvWaitExplosion);
    if (v15 || al::isNerve(this, &sBombHeiNrvKicked) || al::isNerve(this, &sBombHeiNrvTrampleStart) || al::isNerve(this, &sBombHeiNrvTrampleLoop) || al::isNerve(this, &sBombHeiNrvTrampleEnd)) {
        sead::Vector3f* vector3f2 = al::getFrontPtr(this);
        al::rotateVectorDegreeY(vector3f2, mRotateSpeed);
        f32 rotateSpeed = mRotateSpeed;
        mRotateSpeed = rotateSpeed >= 3.5f ? rotateSpeed * 0.96f : 0.0f;
    }
    rp::killByDeathAreaOrFloorCode(this);
}
