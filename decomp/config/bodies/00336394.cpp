s32 al::CollisionPartsKeeperOctree::checkStrikeSphere(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info, bool isMovingReaction)
{
    s32 hitNum = al::checkStrikeSphereList(pool, &mRootNode.mPartsList, info, isMovingReaction);
    for (s32 i = 0; i < 8; i++) {
        al::CollisionPartsOctreeNode* child = mRootNode.mChildren[i];
        if (child != NULL && al::isInBox(*info.mPosition, child->mBox, info.mRadius)) {
            hitNum += checkSphereNode(pool, info, child, isMovingReaction, (void*)&al::checkStrikeSphereList);
        }
    }
    return hitNum;
}
