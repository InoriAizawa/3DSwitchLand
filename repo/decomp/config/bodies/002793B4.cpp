void al::initJointLocalTransController(al::LiveActor* actor, sead::Vector3f* trans, const char* jointName)
{
    al::LayoutAllocator allocator(sead::Heap::getCurrent());
    al::JointControllerCallback* callback = new al::JointControllerCallback((nw::os::IAllocator*)&allocator, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    al::JointLocalTransController* controller = new al::JointLocalTransController(trans, actor->mModelKeeper->findJointIndex(jointName));
    callback->mController = new al::JointLocalTransControllerDelegate(controller, &al::JointLocalTransController::calcJoint);
    al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel)->mPostCalculateCallbacks->pushBack(callback);
}
