void al::AnimCamera::v3()
{
    typedef f32 (*PlayPolicy)(f32 startFrame, f32 endFrame, f32 frame, void* userData);

    nw::gfx::AnimEvaluator* evaluator = (nw::gfx::AnimEvaluator*)mGfxCamera->mAnimBinding->mAnimObjectsBegin[0];
    nw::gfx::AnimFrameController& controller = evaluator->mAnimFrameController;
    f32 frame = ((PlayPolicy)controller.mPlayPolicy)(controller.mStartFrame, controller.mEndFrame, 0.0f, controller.mUserData);
    controller.mLastFrame = controller.mFrame;
    controller.mFrame = frame;
    evaluator->mIsCacheDirty = true;

    mGfxCamera->updateWorldMatrix(mWorldMatrixUpdater);
    mGfxCamera->mLocalTransform.mFlags |= 0x800;
    mGfxCamera->mAnimBinding->evaluate(0);
    mGfxCamera->mAnimBinding->evaluate(1);
    mGfxCamera->updateMatrices();
}
