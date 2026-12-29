void BoneRollerCoasterNrvRun::execute(al::NerveKeeper* a1)
{
    sead::Vector3f newWheelOffsetR;
    sead::Vector3f newWheelOffsetL;
    sead::Vector3f wheelMoveR;
    sead::Vector3f wheelOffsetR;
    sead::Vector3f frontDir;
    sead::Vector3f wheelMoveL;
    sead::Vector3f railDir;
    sead::Vector3f wheelOffsetL;
    sead::Vector3f upDir;
    sead::Vector3f prevTrans;
    sead::Vector3f wheelPosL;
    sead::Vector3f wheelPosR;
    sead::Vector3f newWheelPosL;
    sead::Vector3f newWheelPosR;
    f32 y;
    BoneRollerCoaster* host = (BoneRollerCoaster*)a1->mHost;
    wheelOffsetL.x = 200.0f;
    wheelOffsetL.y = 0.0f;
    wheelOffsetL.z = 0.0f;
    al::multVecPose(&wheelPosL, host, wheelOffsetL);
    wheelOffsetR.x = -200.0f;
    wheelOffsetR.y = 0.0f;
    wheelOffsetR.z = 0.0f;
    al::multVecPose(&wheelPosR, host, wheelOffsetR);
    f32 accel = host->mAccel + 2.0f;
    host->mAccel = accel;
    if (accel > 4.0f) accel = 4.0f;
    s32 v5 = host->unk8C;
    s32 v6 = host->unk90;
    host->mAccel = accel;
    if (v6 != v5) al::startHitReactionStart(host);
    if (al::isActionEnd(host)) al::tryStartAction(host, "BoneRollerCoasterParts");
    host->mSpeed = (host->mSpeed + host->mAccel * 0.25f * 1.15f) * 0.94f;
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) host->mSpeed = 10.0f;
    if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchB(&((al::IUseStageSwitch&)*host))) host->mSpeed = 30.0f;
    sead::Vector3f* trans = &al::getTrans(host);
    f32 x38 = trans->x;
    y = trans->y;
    prevTrans.z = trans->z;
    prevTrans.x = x38;
    prevTrans.y = y;
    railDir = *&sead::Vector3f::ez;
    sead::Vector3f* transPtr = al::getTransPtr(host);
    host->mBlockRailRider->move(transPtr, &railDir, host->mSpeed);
    sead::Vector3f* gravity = &al::getGravity(host);
    host->mSpeed = host->mSpeed + (railDir.x * gravity->x + railDir.y * gravity->y + railDir.z * gravity->z) * 6.0f;
    frontDir = *&sead::Vector3f::ez;
    al::verticalizeVec(&frontDir, al::getGravity(host), railDir);
    if (!al::normalizeOrZero(&frontDir)) {
        sead::Vector3f* gravity2 = &al::getGravity(host);
        f32 x63 = -gravity2->z;
        f32 x64 = -gravity2->y;
        upDir.x = -gravity2->x;
        upDir.y = x64;
        upDir.z = x63;
        al::makeQuatFrontUp(al::getQuatPtr(host), frontDir, upDir);
    }
    newWheelOffsetL.x = 200.0f;
    newWheelOffsetL.y = 0.0f;
    newWheelOffsetL.z = 0.0f;
    al::multVecPose(&newWheelPosL, host, newWheelOffsetL);
    newWheelOffsetR.x = -200.0f;
    newWheelOffsetR.y = 0.0f;
    newWheelOffsetR.z = 0.0f;
    al::multVecPose(&newWheelPosR, host, newWheelOffsetR);
    wheelMoveL.setSub(newWheelPosL, wheelPosL);
    host->mWheelRotateSpeedL = (railDir.x * wheelMoveL.x + railDir.y * wheelMoveL.y + railDir.z * wheelMoveL.z) * 0.01f * 57.295776f;
    wheelMoveR.setSub(newWheelPosR, wheelPosR);
    host->mWheelRotateSpeedR = (railDir.x * wheelMoveR.x + railDir.y * wheelMoveR.y + railDir.z * wheelMoveR.z) * 0.01f * 57.295776f;
    host->mFallVelocity.setSub(al::getTrans(host), prevTrans);
    if (!host->mBlockRailRider->isOnRail()) {
        al::setNerve(host, &sBoneRollerCoasterNrvFall);
        return;
    }
    f32 speed = host->mSpeed;
    f32 x97 = speed * 0.033333335f;
    if (0.0f > x97) {
        x97 = 0.0f;
    } else if (x97 > 1.15f) {
        x97 = 1.15f;
    }
    f32 volume = x97;
    f32 pitch = 0.65f + speed * 0.011111111f;
    if (pitch < 0.65f) {
        pitch = 0.65f;
    } else if (pitch > 1.5f) {
        pitch = 1.5f;
    }
    al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjLvBoneRollerCoasterMove", pitch, volume);
    if (volume > 0.9f) al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjLvBoneRollerCoasterMoveAdd", 1.0f, 1.0f);
    if (host->mBlockRailRider->mIsReachedTerminater) {
        al::startHitReaction(host, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
        host->mSpeed = 0.0f;
        al::setNerve(host, &sBoneRollerCoasterNrvStop);
    }
}
