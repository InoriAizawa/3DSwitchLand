void BalanceTruckNrvRail::execute(al::NerveKeeper* a1)
{
    sead::Vector3f wheelOffsetR2;
    sead::Vector3f wheelOffsetL2;
    sead::Vector3f wheelMoveR;
    sead::Vector3f wheelOffsetR;
    sead::Vector3f frontDir;
    sead::Vector3f wheelMoveL;
    sead::Vector3f railDir;
    sead::Vector3f wheelOffsetL;
    sead::Vector3f lastWheelPosL;
    sead::Vector3f lastWheelPosR;
    sead::Vector3f wheelPosL;
    sead::Vector3f wheelPosR;
    sead::Vector3f upVec;
    BalanceTruck* host = (BalanceTruck*)a1->mHost;
    host->updateTilt();
    wheelOffsetL.x = 200.0f;
    wheelOffsetL.y = 0.0f;
    wheelOffsetL.z = 0.0f;
    al::multVecPose(&lastWheelPosL, host, wheelOffsetL);
    wheelOffsetR.x = -200.0f;
    wheelOffsetR.y = 0.0f;
    wheelOffsetR.z = 0.0f;
    al::multVecPose(&lastWheelPosR, host, wheelOffsetR);
    host->mSpeed = (host->mSpeed + host->mTilt * 0.25f * 1.15f) * 0.94f;
    railDir = *&sead::Vector3f::ez;
    if (al::isExistRail(host)) {
        al::moveSyncRail(host, host->mSpeed);
        if ((al::isRailReachedStart(host) && 0.0f > host->mSpeed) || (al::isRailReachedEnd(host) && host->mSpeed > 0.0f)) host->mSpeed = 0.0f;
        sead::Vector3f* railDirPtr = &al::getRailDir(host);
        railDir.x = railDirPtr->x;
        railDir.y = railDirPtr->y;
        railDir.z = railDirPtr->z;
    }
    frontDir = *&sead::Vector3f::ez;
    al::verticalizeVec(&frontDir, al::getGravity(host), railDir);
    if (!al::normalizeOrZero(&frontDir)) {
        sead::Vector3f* gravity = &al::getGravity(host);
        f32 upZ = -gravity->z;
        f32 upY = -gravity->y;
        upVec.x = -gravity->x;
        upVec.y = upY;
        upVec.z = upZ;
        al::makeQuatFrontUp(al::getQuatPtr(host), frontDir, upVec);
    }
    wheelOffsetL2.x = 200.0f;
    wheelOffsetL2.y = 0.0f;
    wheelOffsetL2.z = 0.0f;
    al::multVecPose(&wheelPosL, host, wheelOffsetL2);
    wheelOffsetR2.x = -200.0f;
    wheelOffsetR2.y = 0.0f;
    wheelOffsetR2.z = 0.0f;
    al::multVecPose(&wheelPosR, host, wheelOffsetR2);
    wheelMoveL.setSub(wheelPosL, lastWheelPosL);
    host->mWheelSpeedL = (railDir.x * wheelMoveL.x + railDir.y * wheelMoveL.y + railDir.z * wheelMoveL.z) * 0.01f * 57.295776f;
    wheelMoveR.setSub(wheelPosR, lastWheelPosR);
    host->mWheelSpeedR = (railDir.x * wheelMoveR.x + railDir.y * wheelMoveR.y + railDir.z * wheelMoveR.z) * 0.01f * 57.295776f;
}
