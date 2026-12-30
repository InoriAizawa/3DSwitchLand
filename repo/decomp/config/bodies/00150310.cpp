void PlayerCollision::checkLowerSphere(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& center, const sead::Vector3f& sideDir, bool isCheckGround, bool isInWater)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f hitOffset;
    sead::Vector3f vector2;
    sead::Vector3f movingPushMax;
    sead::Vector3f pushMax;
    sead::Vector3f movingPushMin;
    sead::Vector3f pushMin;
    sead::Vector3f pushVec;
    sead::Vector3f vector;
    PlayerSphereChecker* sphereChecker16;
    f32 y;
    f32 z;
    f32 x = rp::getPlayerBodyRadius();
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    f32 bodyRadius = x;
    sphereChecker->check(center, bodyRadius);
    s32 i = 0;
    pushMin.x = 0.0f;
    pushMin.y = 0.0f;
    pushMin.z = 0.0f;
    pushMax.x = 0.0f;
    pushMax.y = 0.0f;
    pushMax.z = 0.0f;
    movingPushMin.x = 0.0f;
    movingPushMin.y = 0.0f;
    movingPushMin.z = 0.0f;
    movingPushMax.x = 0.0f;
    movingPushMax.y = 0.0f;
    movingPushMax.z = 0.0f;
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    if (sphereChecker2->getHitNum() != 0) {
        do {
            PlayerSphereChecker* sphereChecker3 = mSphereChecker;
            sead::Vector3f* hitNormal = &sphereChecker3->getHitNormal(i);
            sead::Vector3f* vector3f = &mProperty->mOppositeGravity;
            f32 upDot = vector3f->x * hitNormal->x + vector3f->y * hitNormal->y + vector3f->z * hitNormal->z;
            if (upDot < 0.5f && upDot >= -0.8660254f) addSpherePush(&pushMin, &pushMax, &movingPushMin, &movingPushMax, i, sideDir);
            if (isCheckGround) {
                PlayerSphereChecker* sphereChecker4 = mSphereChecker;
                hitOffset.setSub(sphereChecker4->getHitPos(i), center);
                f32 x19 = hitOffset.x;
                y = hitOffset.y;
                z = hitOffset.z;
                PlayerSphereChecker* sphereChecker5 = mSphereChecker;
                sead::Vector3f* hitNormal7 = &sphereChecker5->getHitNormal(i);
                sead::Vector3f* vector3f2 = &mProperty->mOppositeGravity;
                if (vector3f2->x * hitNormal7->x + vector3f2->y * hitNormal7->y + vector3f2->z * hitNormal7->z >= 0.5f) {
                    PlayerSphereChecker* sphereChecker6 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts = sphereChecker6->getHitCollisionParts(i);
                    if (hitCollisionParts->mFramesSinceMoved != 0) {
                        PlayerProperty* property = mProperty;
                        if (!(property->mFrontVec.x * x19 + property->mFrontVec.y * y + property->mFrontVec.z * z > bodyRadius * -0.4f) && !isInWater) goto LD8;
                    }
                    PlayerSphereChecker* sphereChecker7 = mSphereChecker;
                    sead::Vector3f* vector3f3 = &sphereChecker7->getHitNormal(i);
                    PlayerSphereChecker* sphereChecker8 = mSphereChecker;
                    f32 depth = sphereChecker8->getHitDepth(i) - 1.0f;
                    if (depth < 0.0f) depth = 0.0f;
                    vector.setMul(*vector3f3, depth);
                    vector2 = vector;
                    PlayerSphereChecker* sphereChecker9 = mSphereChecker;
                    vector4.setAdd(vector2, sphereChecker9->getHitMovingReaction(i));
                    pushVec = vector4;
                    addPush(&pushMin, &pushMax, pushVec);
                    PlayerSphereChecker* sphereChecker10 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts7 = sphereChecker10->getHitCollisionParts(i);
                    if (hitCollisionParts7 && hitCollisionParts7->mFramesSinceMoved != 0 && hitCollisionParts7->mPriority == -1) addPush(&movingPushMin, &movingPushMax, pushVec);
                    PlayerSphereChecker* sphereChecker11 = mSphereChecker;
                    PlayerCollisionContact* groundContact = mGroundContact;
                    s32 soundCode = sphereChecker11->getHitSoundCode(i);
                    PlayerSphereChecker* sphereChecker12 = mSphereChecker;
                    s32 wallCode = sphereChecker12->getHitWallCode(i);
                    PlayerSphereChecker* sphereChecker13 = mSphereChecker;
                    s32 floorCode = sphereChecker13->getHitFloorCode(i);
                    PlayerSphereChecker* sphereChecker14 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts13 = sphereChecker14->getHitCollisionParts(i);
                    vcall<void>(groundContact, 0x4, (s32)vector3f3, (s32)hitCollisionParts13, floorCode, depth, wallCode, soundCode);
                    PlayerSphereChecker* sphereChecker15 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts19 = sphereChecker15->getHitCollisionParts(i);
                    addTouchedParts(mGroundParts, hitCollisionParts19);
                }
            }
        LD8:;
            sphereChecker16 = mSphereChecker;
            i++;
        } while ((u32)sphereChecker16->getHitNum() > (u32)i);
    }
    vector3.setAdd(pushMin, pushMax);
    *outPush = vector3;
    vector5.setAdd(movingPushMax, movingPushMin);
    *outMovingPush = vector5;
}
