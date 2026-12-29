void PlayerActionMove::updateAnimBlend(bool isBrake, f32 speed)
{
    PlayerSuperStarDashCounter* superStarDashCounter;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerInput* input = mInput;
    if (input->isHoldDash()) {
        PlayerConst* playerConst2 = rp::getPlayerConst();
        if (speed > playerConst2->getWalkSpeedMax()) {
            u32 dashStartAnimFrame = playerConst->getDashStartAnimFrame();
            u32 dashStartFrame = mDashStartFrame;
            if (dashStartAnimFrame > dashStartFrame) {
                mDashStartFrame = (s32)dashStartFrame + 1;
                u32 dashStartBlendFrame = playerConst->getDashStartBlendFrame();
                f32 dashStartRate = (f32)(u32)mDashStartFrame / (f32)(u32)dashStartBlendFrame;
                if (dashStartRate < 0.0f) {
                    dashStartRate = 0.0f;
                } else if (dashStartRate > 1.0f) {
                    dashStartRate = 1.0f;
                }
                mDashStartRate = dashStartRate;
                goto L6D;
            }
        }
    }
    mDashStartRate *= 0.8f;
    superStarDashCounter = mSuperStarDashCounter;
    if (!superStarDashCounter->isDashFrameMax()) {
        PlayerInput* input2 = mInput;
        if (input2->isHoldDash()) {
            PlayerConst* playerConst3 = rp::getPlayerConst();
            if (speed > playerConst3->getWalkSpeedMax()) {
                f32 animLevel2 = mAnimLevel;
                mAnimLevel = animLevel2 + (2.0f - animLevel2) * 0.2f;
                goto L6D;
            }
        }
        mDashStartFrame = 0;
        f32 walkRate = speed / playerConst->getWalkSpeedMax();
        if (walkRate < 0.0f) {
            walkRate = 0.0f;
        } else if (walkRate > 1.0f) {
            walkRate = 1.0f;
        }
        f32 animLevel = mAnimLevel;
        mAnimLevel = animLevel + (walkRate - animLevel) * 0.2f;
    } else {
        f32 animLevel3 = mAnimLevel;
        mAnimLevel = animLevel3 + (3.0f - animLevel3) * 0.2f;
    }
L6D:;
    f32 moveWeight = 1.0f - mDashStartRate;
    if (isBrake) {
        IUsePlayerAnimator* animator4 = mAnimator;
        animator4->setBlendWeight(0.0f, moveWeight, 0.0f, 0.0f, mDashStartRate);
        return;
    }
    f32 animLevel4 = mAnimLevel;
    if (animLevel4 > 2.0f) {
        IUsePlayerAnimator* animator3 = mAnimator;
        animator3->setBlendWeight(0.0f, 0.0f, (3.0f - animLevel4) * moveWeight, (animLevel4 - 2.0f) * moveWeight, mDashStartRate);
        return;
    }
    if (animLevel4 > 1.0f) {
        IUsePlayerAnimator* animator2 = mAnimator;
        animator2->setBlendWeight(0.0f, (2.0f - animLevel4) * moveWeight, (animLevel4 - 1.0f) * moveWeight, 0.0f, mDashStartRate);
        return;
    }
    f32 blendRate = (animLevel4 - 0.6f) * 2.5f;
    if (blendRate < 0.0f) {
        blendRate = 0.0f;
    } else if (blendRate > 1.0f) {
        blendRate = 1.0f;
    }
    IUsePlayerAnimator* animator = mAnimator;
    animator->setBlendWeight((1.0f - blendRate) * moveWeight, blendRate * moveWeight, 0.0f, 0.0f, mDashStartRate);
}
