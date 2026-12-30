al::JointChain* al::createJointChain(al::LiveActor* actor, s32 jointNum, const char* tipJointName)
{
    al::LayoutAllocator allocator(sead::Heap::getCurrent());
    al::JointControllerCallback* callback = new al::JointControllerCallback((nw::os::IAllocator*)&allocator, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    al::JointChain* jointChain = new al::JointChain(actor->mModelKeeper, jointNum + 2);
    callback->mController = new al::JointChainDelegate(jointChain, &al::JointChain::calcJointMtx);
    al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel)->mPostCalculateCallbacks->pushBack(callback);

    jointChain->addJoint(actor->mModelKeeper->findJointIndex(tipJointName));
    s32 jointIndex = actor->mModelKeeper->findJointIndex(tipJointName);
    for (s32 i = 0; i < jointNum; i++) {
        jointIndex = actor->mModelKeeper->getParentJointIndex(jointIndex);
        jointChain->addJoint(jointIndex);
    }
    return jointChain;
}
