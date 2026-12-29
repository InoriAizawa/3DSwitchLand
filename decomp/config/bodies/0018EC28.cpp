void PlayerActionRolling::setup()
{
    sead::Vector3f vector;
    PlayerProperty* property = mParts->mProperty;
    PlayerRollingParam* param = mParam;
    vector.setMul(property->mFrontVec, param->getStartSpeed());
    property->mVelocity = vector;
    if (!mFigureStatus->isRaccoonDog()) {
        PlayerWearBox* wearBox = mWearBox;
        bool isWearBox = wearBox->isWear();
        IUsePlayerAnimator* animator = mParts->mAnimator;
        PlayerRollingParam* param2 = mParam;
        if (!isWearBox) {
            sead::SafeString actionName(param2->getActionName());
            animator->startAnim(actionName);
        } else {
            sead::SafeString wearBoxActionName(param2->getWearBoxActionName());
            animator->startAnim(wearBoxActionName);
        }
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        PlayerRollingParam* param3 = mParam;
        sead::SafeString rollingName(param3->getActionName());
        mSideAccelFrame = toUInt(animator2->getAnimFrameMaxByName(rollingName) + 1.0f);
        mIsTailAttack = false;
    } else {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        PlayerRollingParam* param4 = mParam;
        sead::SafeString tailAttackName(param4->getActionName());
        mTailAttackEndFrame = toUInt(animator3->getAnimFrameMaxByName(tailAttackName));
        IUsePlayerAnimator* animator4 = mParts->mAnimator;
        sead::SafeString groundName("TailAttackSquatGround");
        animator4->startAnim(groundName);
        IUsePlayerTailAttack* tailAttack = mTailAttack;
        tailAttack->validateTailAttackSensor();
        mIsTailAttack = true;
        mTailAttackFrame = 0;
    }
    IUsePlayerInputFrame* inputTriggerResetter = mParts->mInputTriggerResetter;
    inputTriggerResetter->resetTriggerFrames();
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
    mFrame = 0;
}
