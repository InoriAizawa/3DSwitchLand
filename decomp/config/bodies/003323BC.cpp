s32 al::CollisionParts::checkStrikeSphereForPlayerCore(al::SphereHitInfoPool* pool, const sead::Vector3f& position, const sead::Vector3f& localPosition, f32 localRadius, const sead::Vector3f& movingReaction, al::TriangleFilterBase* triangleFilter)
{
    sead::Vector3f hitPosition;
    al::KCHitInfo* kCHitInfo;
    al::SphereHitInfo* sphereHitInfo;
    s32 v = pool->mMaxHitInfoNum - pool->mHitInfoNum;
    sKCHitInfoBuffer.mCount = 0;
    sKCHitInfoBuffer.mHead = 0;
    mCollisionServer->checkSphereForPlayer(localPosition, v, &sKCHitInfoBuffer, localRadius);
    s32 count = sKCHitInfoBuffer.mCount;
    s32 i = 0;
    s32 v4 = i;
    if (count != 0) {
        do {
            if ((u32)sKCHitInfoBuffer.mCount <= (u32)v4) {
                kCHitInfo = NULL;
            } else {
                s32 capacity = sKCHitInfoBuffer.mCapacity;
                al::KCHitInfo* buffer = sKCHitInfoBuffer.mBuffer;
                s32 v5 = sKCHitInfoBuffer.mHead + v4;
                if (capacity <= v5) v5 -= capacity;
                kCHitInfo = &buffer[v5];
            }
            calcCollidePosition(&hitPosition, localPosition, kCHitInfo->mPrism, kCHitInfo->mLocation);
            if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) {
                sphereHitInfo = NULL;
            } else {
                al::SphereHitInfo* freeHitInfo = pool->mFreeHitInfo;
                if (freeHitInfo) {
                    pool->mFreeHitInfo = (al::SphereHitInfo*)freeHitInfo->mTriangle.mCollisionParts;
                    __aeabi_memclr(freeHitInfo, 0x88);
                    new (freeHitInfo) al::SphereHitInfo();
                    sphereHitInfo = freeHitInfo;
                } else {
                    sphereHitInfo = NULL;
                }
                s32 hitInfoNum = pool->mHitInfoNum;
                if (hitInfoNum < pool->mMaxHitInfoNum) {
                    pool->mHitInfos[hitInfoNum] = sphereHitInfo;
                    pool->mHitInfoNum++;
                }
            }
            al::SphereHitInfo* sphereHitInfo2 = sphereHitInfo;
            sphereHitInfo->mSpherePosition.x = position.x;
            sphereHitInfo->mSpherePosition.y = position.y;
            sphereHitInfo->mSpherePosition.z = position.z;
            transformVector(&sphereHitInfo->mHitPosition, &mBaseMtx, &hitPosition);
            sphereHitInfo2->mTriangle.fillData(this, kCHitInfo->mPrism);
            if (!triangleFilter || vcall<s32>(triangleFilter, 0x0, (s32)sphereHitInfo2) == 0) {
                sphereHitInfo2->mDepth = kCHitInfo->mDistance * mInvScaleReciprocal;
                sphereHitInfo2->mMovingReaction.x = movingReaction.x;
                sphereHitInfo2->mMovingReaction.y = movingReaction.y;
                sphereHitInfo2->mMovingReaction.z = movingReaction.z;
                sphereHitInfo2->mHitLocation = kCHitInfo->mLocation;
                al::parallelizeVec(&sphereHitInfo2->mMovingReaction, sphereHitInfo2->mTriangle.mNormals[0], sphereHitInfo2->mMovingReaction);
                i++;
            } else {
                s32 hitInfoNum2 = pool->mHitInfoNum;
                s32 v14 = hitInfoNum2 - 1;
                do {
                    al::SphereHitInfo* hitInfos = pool->mHitInfos[v14];
                    v14++;
                    hitInfos->mTriangle.mCollisionParts = (al::CollisionParts*)pool->mFreeHitInfo;
                    pool->mFreeHitInfo = hitInfos;
                } while (v14 < hitInfoNum2);
                ((sead::PtrArrayImpl*)pool)->erase(hitInfoNum2 - 1, 1);
            }
            v4++;
        } while ((u32)v4 < (u32)count);
    }
    return i;
}
