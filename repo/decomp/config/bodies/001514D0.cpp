void PlayerCollision::recordWallHit(s32 index, const sead::Vector3f& sideDir)
{
    sead::Vector3f rightOffset;
    sead::Vector3f leftOffset;
    sead::Vector3f wallDir;
    PlayerSphereChecker* sphereChecker5;
    PlayerCollisionContact* frontWallContact;
    PlayerSphereChecker* sphereChecker7;
    s32 frontFloorCode;
    s32 frontWallCode;
    s32 frontSoundCode;
    PlayerSphereChecker* sphereChecker8;
    al::CollisionParts* hitCollisionParts;
    PlayerSphereChecker* sphereChecker9;
    al::CollisionParts* hitCollisionParts7;
    PlayerSphereChecker* sphereChecker6;
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    sead::Vector3f* hitNormal_ = &sphereChecker->getHitNormal(index);
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    f32 hitDepth3 = sphereChecker2->getHitDepth(index);
    PlayerSphereChecker* sphereChecker3 = mSphereChecker;
    f32 depth = hitDepth3;
    s32 wallCode = sphereChecker3->getHitWallCode(index);
    PlayerSphereChecker* sphereChecker4 = mSphereChecker;
    sead::Vector3f* hitPos = &sphereChecker4->getHitPos(index);
    mFrontWallInfo->update(mProperty, *hitPos, *hitNormal_, wallCode);
    wallDir = *hitNormal_;
    al::verticalizeVec(&wallDir, mProperty->mOppositeGravity, wallDir);
    al::normalize(&wallDir);
    if (!rp::isDirAgainstFront(wallDir, mProperty->mFrontVec) || isWallBelowHit(index)) {
        if (!rp::isDirAlongFront(wallDir, mProperty->mFrontVec)) {
            if (!(sideDir.x * wallDir.x + sideDir.y * wallDir.y + sideDir.z * wallDir.z <= 0.0f)) {
                PlayerSphereChecker* sphereChecker10 = mSphereChecker;
                PlayerCollisionContact* leftWallContact = mLeftWallContact;
                s32 leftSoundCode = sphereChecker10->getHitSoundCode(index);
                PlayerSphereChecker* sphereChecker11 = mSphereChecker;
                s32 leftWallCode = sphereChecker11->getHitWallCode(index);
                PlayerSphereChecker* sphereChecker12 = mSphereChecker;
                s32 leftFloorCode = sphereChecker12->getHitFloorCode(index);
                PlayerSphereChecker* sphereChecker13 = mSphereChecker;
                al::CollisionParts* collisionParts = sphereChecker13->getHitCollisionParts(index);
                vcall<void>(leftWallContact, 0x4, (s32)hitNormal_, (s32)collisionParts, leftFloorCode, depth, leftWallCode, leftSoundCode);
                PlayerSphereChecker* sphereChecker14 = mSphereChecker;
                sead::Vector3f* hitPos7 = &sphereChecker14->getHitPos(index);
                leftOffset.setSub(*hitPos7, mProperty->mPosition);
                sead::Vector3f* vector3f2 = &mProperty->mFrontVec;
                if (leftOffset.x * vector3f2->x + leftOffset.y * vector3f2->y + leftOffset.z * vector3f2->z > 0.0f) goto L107;
            } else {
                PlayerSphereChecker* sphereChecker15 = mSphereChecker;
                PlayerCollisionContact* rightWallContact = mRightWallContact;
                s32 rightSoundCode = sphereChecker15->getHitSoundCode(index);
                PlayerSphereChecker* sphereChecker16 = mSphereChecker;
                s32 rightWallCode = sphereChecker16->getHitWallCode(index);
                PlayerSphereChecker* sphereChecker17 = mSphereChecker;
                s32 rightFloorCode = sphereChecker17->getHitFloorCode(index);
                PlayerSphereChecker* sphereChecker18 = mSphereChecker;
                al::CollisionParts* collisionParts2 = sphereChecker18->getHitCollisionParts(index);
                vcall<void>(rightWallContact, 0x4, (s32)hitNormal_, (s32)collisionParts2, rightFloorCode, depth, rightWallCode, rightSoundCode);
                PlayerSphereChecker* sphereChecker19 = mSphereChecker;
                sead::Vector3f* hitPos13 = &sphereChecker19->getHitPos(index);
                rightOffset.setSub(*hitPos13, mProperty->mPosition);
                sead::Vector3f* vector3f3 = &mProperty->mFrontVec;
                if (rightOffset.x * vector3f3->x + rightOffset.y * vector3f3->y + rightOffset.z * vector3f3->z > 0.0f) goto L107;
            }
        } else {
            PlayerSphereChecker* sphereChecker21 = mSphereChecker;
            PlayerCollisionContact* backWallContact = mBackWallContact;
            s32 backSoundCode = sphereChecker21->getHitSoundCode(index);
            PlayerSphereChecker* sphereChecker22 = mSphereChecker;
            s32 backWallCode = sphereChecker22->getHitWallCode(index);
            PlayerSphereChecker* sphereChecker23 = mSphereChecker;
            s32 backFloorCode = sphereChecker23->getHitFloorCode(index);
            PlayerSphereChecker* sphereChecker24 = mSphereChecker;
            al::CollisionParts* hitCollisionParts29 = sphereChecker24->getHitCollisionParts(index);
            vcall<void>(backWallContact, 0x4, (s32)hitNormal_, (s32)hitCollisionParts29, backFloorCode, depth, backWallCode, backSoundCode);
        }
        return;
    }
    sphereChecker5 = mSphereChecker;
    frontWallContact = mFrontWallContact;
    frontSoundCode = sphereChecker5->getHitSoundCode(index);
    sphereChecker6 = mSphereChecker;
    frontWallCode = sphereChecker6->getHitWallCode(index);
    sphereChecker7 = mSphereChecker;
    frontFloorCode = sphereChecker7->getHitFloorCode(index);
    sphereChecker8 = mSphereChecker;
    hitCollisionParts = sphereChecker8->getHitCollisionParts(index);
    vcall<void>(frontWallContact, 0x4, (s32)hitNormal_, (s32)hitCollisionParts, frontFloorCode, depth, frontWallCode, frontSoundCode);
    sphereChecker9 = mSphereChecker;
    hitCollisionParts7 = sphereChecker9->getHitCollisionParts(index);
    addTouchedParts(mFrontWallParts, hitCollisionParts7);
L107:;
    PlayerSphereChecker* sphereChecker20 = mSphereChecker;
    al::CollisionParts* hitCollisionParts23 = sphereChecker20->getHitCollisionParts(index);
    addTouchedParts(mWallParts, hitCollisionParts23);
}
