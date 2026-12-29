void PlayerCollision::checkUpperSphere(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& center, const sead::Vector3f& sideDir)
{
    s32 work[33];
    PlayerSphereChecker* sphereChecker19;
    PlayerSphereChecker* sphereChecker20;
    al::CollisionParts* hitCollisionParts24;
    sead::Vector3f* vector3f3;
    PlayerSphereChecker* sphereChecker6;
    PlayerSphereChecker* sphereChecker7;
    al::CollisionParts* hitCollisionParts;
    PlayerSphereChecker* sphereChecker8;
    PlayerSphereChecker* sphereChecker10;
    PlayerCollisionContact* ceilingContact;
    s32 soundCode;
    PlayerSphereChecker* sphereChecker11;
    s32 wallCode;
    PlayerSphereChecker* sphereChecker12;
    PlayerSphereChecker* sphereChecker13;
    PlayerSphereChecker* sphereChecker14;
    f32 hitDepth14;
    PlayerSphereChecker* sphereChecker15;
    f32 depth;
    sead::Vector3f* hitNormal12;
    PlayerSphereChecker* sphereChecker9;
    PlayerSphereChecker* sphereChecker16;
    al::CollisionParts* hitCollisionParts12;
    PlayerSphereChecker* sphereChecker17;
    sead::Vector3f* hitPos;
    PlayerProperty* property2;
    PlayerSphereChecker* sphereChecker18;
    al::CollisionParts* hitCollisionParts18;
    PlayerSphereChecker* sphereChecker21;
    s32 z;
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    f32 x = rp::getPlayerBodyRadius();
    sphereChecker->check(center, x);
    s32 i = 0;
    field<f32>(work, 0x50) = 0.0f;
    field<f32>(work, 0x54) = 0.0f;
    field<f32>(work, 0x58) = 0.0f;
    field<f32>(work, 0x5C) = 0.0f;
    field<f32>(work, 0x60) = 0.0f;
    field<f32>(work, 0x64) = 0.0f;
    field<f32>(work, 0x20) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x28) = 0.0f;
    field<f32>(work, 0x68) = 0.0f;
    field<f32>(work, 0x6C) = 0.0f;
    field<f32>(work, 0x70) = 0.0f;
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    if (sphereChecker2->getHitNum() != 0) {
        do {
            PlayerSphereChecker* sphereChecker3 = mSphereChecker;
            sead::Vector3f* hitNormal_ = &sphereChecker3->getHitNormal(i);
            PlayerSphereChecker* sphereChecker4 = mSphereChecker;
            sead::Vector3f* hitMovingReaction = &sphereChecker4->getHitMovingReaction(i);
            if (!(hitNormal_->x * hitMovingReaction->x + hitNormal_->y * hitMovingReaction->y + hitNormal_->z * hitMovingReaction->z > 0.0f)) {
                field<f32>(work, 0x2C) = 0.0f;
                field<f32>(work, 0x30) = 0.0f;
                field<f32>(work, 0x34) = 0.0f;
            } else {
                PlayerSphereChecker* sphereChecker5 = mSphereChecker;
                sead::Vector3f* hitMovingReaction7 = &sphereChecker5->getHitMovingReaction(i);
                s32 x9 = bits(hitMovingReaction7->x);
                z = bits(hitMovingReaction7->z);
                field<s32>(work, 0x30) = bits(hitMovingReaction7->y);
                field<s32>(work, 0x2C) = x9;
                field<s32>(work, 0x34) = z;
            }
            f32 sizeChangeRate = (f32)(u32)mSizeChangeTimer;
            if (sizeChangeRate < 0.0f) {
                sizeChangeRate = 0.0f;
            } else if (sizeChangeRate > 1.0f) {
                sizeChangeRate = 1.0f;
            }
            s32 v5 = bits(sizeChangeRate);
            if (mIsSmallBody || v5 == 0x3F800000) {
                PlayerProperty* property = mProperty;
                f32 x11 = property->mOppositeGravity.x * hitNormal_->x + property->mOppositeGravity.y * hitNormal_->y + property->mOppositeGravity.z * hitNormal_->z;
                if (x11 < 0.5f && x11 >= -0.8660254f) goto L6B;
            } else {
                sead::Vector3f* vector3f2 = &mProperty->mOppositeGravity;
                f32 x12 = vector3f2->x * hitNormal_->x + vector3f2->y * hitNormal_->y + vector3f2->z * hitNormal_->z;
                if (x12 < 0.70710677f && x12 >= -0.8660254f) goto L6B;
            }
            vector3f3 = &mProperty->mOppositeGravity;
            if (vector3f3->x * hitNormal_->x + vector3f3->y * hitNormal_->y + vector3f3->z * hitNormal_->z >= -0.8660254f) goto L147;
            sphereChecker6 = mSphereChecker;
            ((sead::Vector3f*)((s32)work + 0x38))->setMul(*hitNormal_, sphereChecker6->getHitDepth(i));
            copy<3>((void*)((s32)work + 0x14), (void*)((s32)work + 0x38));
            ((sead::Vector3f*)((s32)work + 0x38))->setAdd(*(sead::Vector3f*)((s32)work + 0x14), *(sead::Vector3f*)((s32)work + 0x2C));
            copy<3>((void*)((s32)work + 0x74), (void*)((s32)work + 0x38));
            addPush((sead::Vector3f*)((s32)work + 0x50), (sead::Vector3f*)((s32)work + 0x5C), *(sead::Vector3f*)((s32)work + 0x74));
            sphereChecker7 = mSphereChecker;
            hitCollisionParts = sphereChecker7->getHitCollisionParts(i);
            if (hitCollisionParts && hitCollisionParts->mFramesSinceMoved != 0 && hitCollisionParts->mPriority == -1) addPush((sead::Vector3f*)((s32)work + 32), (sead::Vector3f*)((s32)work + 0x68), *(sead::Vector3f*)((s32)work + 0x74));
            sphereChecker8 = mSphereChecker;
            sphereChecker8->getHitNormal(i);
            sphereChecker9 = mSphereChecker;
            sphereChecker9->getHitDepth(i);
            sphereChecker10 = mSphereChecker;
            ceilingContact = mCeilingContact;
            soundCode = sphereChecker10->getHitSoundCode(i);
            sphereChecker11 = mSphereChecker;
            wallCode = sphereChecker11->getHitWallCode(i);
            sphereChecker12 = mSphereChecker;
            field<s32>(work, 0x3C) = sphereChecker12->getHitFloorCode(i);
            sphereChecker13 = mSphereChecker;
            field<s32>(work, 0x40) = (s32)sphereChecker13->getHitCollisionParts(i);
            sphereChecker14 = mSphereChecker;
            hitDepth14 = sphereChecker14->getHitDepth(i);
            sphereChecker15 = mSphereChecker;
            depth = hitDepth14;
            hitNormal12 = &sphereChecker15->getHitNormal(i);
            vcall<void>(ceilingContact, 0x4, (s32)hitNormal12, field<s32>(work, 0x40), field<s32>(work, 0x3C), depth, wallCode, soundCode);
            sphereChecker16 = mSphereChecker;
            hitCollisionParts12 = sphereChecker16->getHitCollisionParts(i);
            addTouchedParts(mCeilingParts, hitCollisionParts12);
            sphereChecker17 = mSphereChecker;
            hitPos = &sphereChecker17->getHitPos(i);
            ((sead::Vector3f*)((s32)work + 0x38))->setSub(*hitPos, mProperty->mPosition);
            property2 = mProperty;
            if (!(field<f32>(work, 0x38) * property2->mFrontVec.x + field<f32>(work, 0x3C) * property2->mFrontVec.y + field<f32>(work, 0x40) * property2->mFrontVec.z > 0.0f)) goto L147;
            sphereChecker18 = mSphereChecker;
            hitCollisionParts18 = sphereChecker18->getHitCollisionParts(i);
            addTouchedParts(mWallParts, hitCollisionParts18);
            goto L147;
        L6B:;
            sphereChecker19 = mSphereChecker;
            ((sead::Vector3f*)((s32)work + 0x44))->setMul(*hitNormal_, sphereChecker19->getHitDepth(i));
            copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0x44));
            ((sead::Vector3f*)((s32)work + 0x44))->setAdd(*(sead::Vector3f*)((s32)work + 16), *(sead::Vector3f*)((s32)work + 0x2C));
            copy<3>((void*)((s32)work + 0x38), (void*)((s32)work + 0x44));
            addPush((sead::Vector3f*)((s32)work + 0x50), (sead::Vector3f*)((s32)work + 0x5C), *(sead::Vector3f*)((s32)work + 0x38));
            sphereChecker20 = mSphereChecker;
            hitCollisionParts24 = sphereChecker20->getHitCollisionParts(i);
            if (hitCollisionParts24 && hitCollisionParts24->mFramesSinceMoved != 0 && hitCollisionParts24->mPriority == -1) addPush((sead::Vector3f*)((s32)work + 32), (sead::Vector3f*)((s32)work + 0x68), *(sead::Vector3f*)((s32)work + 0x38));
            recordWallHit(i, sideDir);
            if (rp::isDirAgainstFront(*hitNormal_, mProperty->mFrontVec)) mIsTouchUpperFrontWall = true;
        L147:;
            sphereChecker21 = mSphereChecker;
            i++;
        } while ((u32)sphereChecker21->getHitNum() > (u32)i);
    }
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 0x50), *(sead::Vector3f*)((s32)work + 0x5C));
    copy<3>(outPush, work);
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 32), *(sead::Vector3f*)((s32)work + 0x68));
    copy<3>(outMovingPush, work);
}
