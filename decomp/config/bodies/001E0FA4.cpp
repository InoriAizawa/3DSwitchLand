s32 al::checkStrikeSphereList(al::SphereHitInfoPool* pool, sead::ListImpl* partsList, const al::SphereCheckInfo& info, s32 isMovingReaction)
{
    s32 hitNum = 0;
    for (sead::ListNode* node = partsList->mStartEnd.mNext; node != &partsList->mStartEnd; node = node->mNext) {
        al::CollisionParts* parts = ((al::CollisionParts*)node)->mListData;
        if (al::isInvalidParts(parts, (al::CheckInfoBase*)&info) || al::isOutOfSphere(parts, *info.mPosition, info.mRadius)) continue;
        hitNum += parts->checkStrikeSphere(pool, *info.mPosition, isMovingReaction, info.mRadius, info.mTriangleFilter);
        if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) break;
    }
    return hitNum;
}
